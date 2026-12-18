/*
  EEPROM.cpp: flash-emulated EEPROM for the AT32F403A BlackPill. See EEPROM.h for the API.

  Flash layout (bank 2, 2 KB sectors, from Artery's AT32F403A_1024 flash algorithm):
    0x080FA000 .. 0x080FFFFF  three pages of 8 KB (four sectors each)
  Page layout:
    +0     magic word (programmed last: a page is valid only once it is there)
    +4     sequence number (the valid page with the highest one is the current page)
    +8     4096-byte snapshot of the EEPROM contents
    +4104  1022 log records of one 32-bit word each, appended in order:
             bits 0-11 address, bit 14 first of a group, bit 15 last of a group,
             bits 16-23 value, bits 24-31 CRC-8 of bits 0-23
  Loading: snapshot, then every complete group of valid records in order. A group without
  its last record (power lost during the write) is ignored, so each write, put() or commit()
  is all or nothing. When the log is full, the RAM copy is written to the oldest page with a
  higher sequence number; the current page stays valid until the new one is complete.
*/

#include "EEPROM.h"

#include <string.h>

#include "at32f403a_407.h"

EEPROMClass EEPROM;

namespace {

const uint32_t kStart = 0x080FA000UL;
const uint32_t kSectorSize = 2048;
const uint32_t kSectorsPerPage = 4;
const uint32_t kPageSize = kSectorSize * kSectorsPerPage;
const int kPages = 3;
const uint32_t kSize = EEPROM_EMULATION_SIZE;
const uint32_t kSnapshotOffset = 8;
const uint32_t kRecordsOffset = kSnapshotOffset + kSize;
const uint32_t kRecordsPerPage = (kPageSize - kRecordsOffset) / 4;
const uint32_t kMagic = 0x45450110UL;  // "EE", format 1, size 0x10 x 256 bytes
const uint32_t kErased = 0xFFFFFFFFUL;
const uint32_t kFirst = 0x4000UL;
const uint32_t kLast = 0x8000UL;
const uint32_t kBank2Flags = FLASH_BANK2_ODF_FLAG | FLASH_BANK2_PRGMERR_FLAG | FLASH_BANK2_EPPERR_FLAG;

static_assert(kStart + kPages * kPageSize == FLASH_BANK2_END_ADDR + 1, "EEPROM area must end at the top of flash");
static_assert(kStart >= FLASH_BANK2_START_ADDR, "EEPROM area must be in bank 2");
static_assert(kSize <= 4096, "the record address field has 12 bits");

uint32_t shadowWords[kSize / 4];                       // word-aligned RAM copy
uint8_t *const shadow = reinterpret_cast<uint8_t *>(shadowWords);
uint32_t dirty[kSize / 32];                            // one bit per changed byte
uint32_t dirtyCount = 0;
bool loaded = false;
bool buffered = false;
int activePage = -1;                                   // -1: no valid page yet
uint32_t activeSeq = 0;
uint32_t nextRecord = 0;

inline uint32_t pageAddr(int page) { return kStart + (uint32_t)page * kPageSize; }
inline uint32_t recordAddr(int page, uint32_t i) { return pageAddr(page) + kRecordsOffset + 4 * i; }
inline uint32_t flashWord(uint32_t addr) { return *reinterpret_cast<volatile const uint32_t *>(addr); }

uint8_t crc8(uint32_t v) {  // CRC-8, polynomial 0x07, over the three low bytes
  uint8_t crc = 0;
  for (int b = 0; b < 3; b++) {
    crc ^= (uint8_t)(v >> (8 * b));
    for (int i = 0; i < 8; i++) crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x07) : (uint8_t)(crc << 1);
  }
  return crc;
}

uint32_t makeRecord(uint32_t idx, uint8_t val, bool first, bool last) {
  uint32_t r = idx | (first ? kFirst : 0) | (last ? kLast : 0) | ((uint32_t)val << 16);
  return r | ((uint32_t)crc8(r) << 24);
}

bool recordValid(uint32_t r) {
  if (r == kErased) return false;
  if (r & 0x3000UL) return false;
  if ((r & 0x0FFFUL) >= kSize) return false;
  return crc8(r & 0x00FFFFFFUL) == (uint8_t)(r >> 24);
}

bool pageValid(int page) {
  return flashWord(pageAddr(page)) == kMagic && flashWord(pageAddr(page) + 4) != kErased;
}

void load() {
  loaded = true;
  activePage = -1;
  for (int p = 0; p < kPages; p++) {
    if (!pageValid(p)) continue;
    uint32_t seq = flashWord(pageAddr(p) + 4);
    if (activePage < 0 || seq > activeSeq) {
      activePage = p;
      activeSeq = seq;
    }
  }
  memset(dirty, 0, sizeof(dirty));
  dirtyCount = 0;
  if (activePage < 0) {
    memset(shadow, 0xFF, kSize);  // blank EEPROM reads 0xFF, as on an AVR
    nextRecord = 0;
    return;
  }
  memcpy(shadow, reinterpret_cast<const void *>(pageAddr(activePage) + kSnapshotOffset), kSize);
  int32_t groupStart = -1;
  uint32_t i = 0;
  for (; i < kRecordsPerPage; i++) {
    uint32_t r = flashWord(recordAddr(activePage, i));
    if (r == kErased) break;  // end of the log
    if (!recordValid(r)) {    // torn write: drop the group it belongs to
      groupStart = -1;
      continue;
    }
    if (r & kFirst) groupStart = (int32_t)i;
    if (groupStart < 0) continue;
    if (r & kLast) {
      for (uint32_t j = (uint32_t)groupStart; j <= i; j++) {
        uint32_t g = flashWord(recordAddr(activePage, j));
        shadow[g & 0x0FFFUL] = (uint8_t)(g >> 16);
      }
      groupStart = -1;
    }
  }
  nextRecord = i;
}

inline void ensureLoaded() {
  if (!loaded) load();
}

inline bool inRange(int idx) { return idx >= 0 && (uint32_t)idx < kSize; }

void setByte(int idx, uint8_t val) {
  if (shadow[idx] == val) return;
  shadow[idx] = val;
  uint32_t bit = 1UL << (idx & 31);
  if (!(dirty[idx >> 5] & bit)) {
    dirty[idx >> 5] |= bit;
    dirtyCount++;
  }
}

// --- flash access (bank 2 only, so code in bank 1 keeps running) ---

void flashOpen() {
  if (FLASH->ctrl2_bit.oplk) flash_bank2_unlock();
}

void flashClose() { flash_bank2_lock(); }

bool programWord(uint32_t addr, uint32_t value) {
  uint32_t now = flashWord(addr);
  if (now == value) return true;
  if (now != kErased) return false;
  flash_flag_clear(kBank2Flags);
  if (flash_word_program(addr, value) != FLASH_OPERATE_DONE) return false;
  return flashWord(addr) == value;
}

bool sectorBlank(uint32_t addr) {
  for (uint32_t a = addr; a < addr + kSectorSize; a += 4)
    if (flashWord(a) != kErased) return false;
  return true;
}

bool erasePage(int page) {
  for (uint32_t s = 0; s < kSectorsPerPage; s++) {
    uint32_t addr = pageAddr(page) + s * kSectorSize;
    if (sectorBlank(addr)) continue;  // never erase what is already erased
    flash_flag_clear(kBank2Flags);
    if (flash_sector_erase(addr) != FLASH_OPERATE_DONE) return false;
    if (!sectorBlank(addr)) return false;
  }
  return true;
}

// Write the whole RAM copy to a fresh page with the next sequence number.
bool writeNewPage() {
  int tries = (activePage < 0) ? kPages : kPages - 1;
  int target = (activePage < 0) ? 0 : activePage;
  for (int t = 0; t < tries; t++) {
    target = (activePage < 0) ? t : (target + 1) % kPages;
    if (!erasePage(target)) continue;
    uint32_t base = pageAddr(target) + kSnapshotOffset;
    bool ok = true;
    for (uint32_t w = 0; ok && w < kSize / 4; w++)
      if (shadowWords[w] != kErased) ok = programWord(base + 4 * w, shadowWords[w]);
    uint32_t seq = activeSeq + 1;
    ok = ok && programWord(pageAddr(target) + 4, seq) && programWord(pageAddr(target), kMagic);
    if (!ok) continue;
    activePage = target;
    activeSeq = seq;
    nextRecord = 0;
    return true;
  }
  return false;
}

// Append the dirty bytes as one group of log records.
bool appendDirty() {
  uint32_t n = 0;
  for (uint32_t w = 0; w < kSize / 32; w++) {
    for (uint32_t bits = dirty[w]; bits != 0; bits &= bits - 1) {
      uint32_t idx = 32 * w + (uint32_t)__builtin_ctz(bits);
      n++;
      uint32_t r = makeRecord(idx, shadow[idx], n == 1, n == dirtyCount);
      if (!programWord(recordAddr(activePage, nextRecord), r)) {
        nextRecord = kRecordsPerPage;  // slot unusable: the next write starts a new page
        return false;
      }
      nextRecord++;
    }
  }
  return true;
}

}  // namespace

namespace at32_eeprom {

uint8_t read(int idx) {
  ensureLoaded();
  return inRange(idx) ? shadow[idx] : 0xFF;
}

void write(int idx, uint8_t val) {
  ensureLoaded();
  if (!inRange(idx)) return;
  setByte(idx, val);
  if (!buffered) commit();
}

void putBytes(int idx, const uint8_t *src, size_t len) {
  ensureLoaded();
  for (size_t i = 0; i < len; i++)
    if (inRange(idx + (int)i)) setByte(idx + (int)i, src[i]);
  if (!buffered) commit();
}

void getBytes(int idx, uint8_t *dst, size_t len) {
  ensureLoaded();
  for (size_t i = 0; i < len; i++) dst[i] = inRange(idx + (int)i) ? shadow[idx + (int)i] : 0xFF;
}

void setBuffered() {
  ensureLoaded();
  buffered = true;
}

bool commit() {
  ensureLoaded();
  if (dirtyCount == 0) return true;
  flashOpen();
  bool ok = false;
  if (activePage >= 0 && nextRecord + dirtyCount <= kRecordsPerPage) ok = appendDirty();
  if (!ok) ok = writeNewPage();
  flashClose();
  if (ok) {
    memset(dirty, 0, sizeof(dirty));
    dirtyCount = 0;
  }
  return ok;
}

}  // namespace at32_eeprom
