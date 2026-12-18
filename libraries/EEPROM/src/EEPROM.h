/*
  EEPROM.h: EEPROM emulated in flash for the AT32F403A BlackPill (KenjutsuGH:at32).

  The API follows the Arduino AVR EEPROM library: read, write, update, get, put, length,
  EEPROM[i] and begin()/end() iterators. EEPROM.begin(n) and commit() work as on the ESP
  boards: after begin(n), writes wait in RAM until commit().

  4 KB (EEPROM.length() == 4096), stored in the top 24 KB of flash, 0x080FA000 to
  0x080FFFFF (bank 2). The linker script ends the sketch area below it, and pyOCD and
  dfu-util erase only the sectors a sketch occupies, so the data survives re-uploads.
  A RAM copy (4 KB plus 512 bytes) is loaded from flash at first use.

  Writes:
  - Without begin(n), write(), update(), put() and EEPROM[i] = v are stored in flash at
    once, as on an AVR. put() stores the whole object in one step.
  - After begin(n) (n is accepted for ESP compatibility; length() stays 4096), changes
    stay in RAM until commit(). end() also commits. commit() returns false if flash failed.
  - A byte written with the value it already holds causes no flash access, so write() and
    update() behave alike and repeated updates with the same value never wear the flash.
  - Each changed byte is appended to a log (4 bytes of flash). When the 1022-entry log of a
    page is full, the current contents go to the next of three 8 KB pages, which erases
    that page (four 2 KB sectors, measured in the README). Each sector is erased once per
    3066 changed bytes, so the flash endurance (erase cycles per sector) times 3066 is the
    total number of byte changes before wear matters, spread over any addresses.
  - A power loss during a write keeps either the old or the new contents of the whole
    write (one byte, one put(), or one commit()), never a mix and never both copies lost.
  - Code keeps running during a flash write: interrupts (USB CDC included) are not blocked.
    Do not call EEPROM functions from an interrupt handler.
*/

#ifndef EEPROM_h
#define EEPROM_h

#include <stddef.h>
#include <stdint.h>

#if defined(AT32F402_405_SERIES)
#error "EEPROM is not supported on the AT32F405 board yet"
#elif !defined(AT32F403ACGU7)
#error "EEPROM is only supported on the AT32F403ACGU7 BlackPill"
#endif

#define EEPROM_EMULATION_SIZE 4096
#ifndef E2END
#define E2END (EEPROM_EMULATION_SIZE - 1)
#endif

namespace at32_eeprom {
uint8_t read(int idx);
void write(int idx, uint8_t val);                          // commits at once unless buffered
void putBytes(int idx, const uint8_t *src, size_t len);     // one atomic step unless buffered
void getBytes(int idx, uint8_t *dst, size_t len);
void setBuffered();
bool commit();
}

// A reference to one EEPROM byte, as on AVR: reads and assignments go to the EEPROM.
struct EERef {
  EERef(const int index) : index(index) {}

  uint8_t operator*() const { return at32_eeprom::read(index); }
  operator uint8_t() const { return **this; }

  EERef &operator=(const EERef &ref) { return *this = *ref; }
  EERef &operator=(uint8_t in) { at32_eeprom::write(index, in); return *this; }
  EERef &operator+=(uint8_t in) { return *this = **this + in; }
  EERef &operator-=(uint8_t in) { return *this = **this - in; }
  EERef &operator*=(uint8_t in) { return *this = **this * in; }
  EERef &operator/=(uint8_t in) { return *this = **this / in; }
  EERef &operator^=(uint8_t in) { return *this = **this ^ in; }
  EERef &operator%=(uint8_t in) { return *this = **this % in; }
  EERef &operator&=(uint8_t in) { return *this = **this & in; }
  EERef &operator|=(uint8_t in) { return *this = **this | in; }
  EERef &operator<<=(uint8_t in) { return *this = **this << in; }
  EERef &operator>>=(uint8_t in) { return *this = **this >> in; }

  EERef &update(uint8_t in) { return *this = in; }  // write() already skips equal values

  EERef &operator++() { return *this += 1; }
  EERef &operator--() { return *this -= 1; }
  uint8_t operator++(int) { uint8_t old = **this; ++(*this); return old; }
  uint8_t operator--(int) { uint8_t old = **this; --(*this); return old; }

  int index;
};

// A position in the EEPROM, used as an iterator: for (EERef cell : EEPROM) { ... }
struct EEPtr {
  EEPtr(const int index) : index(index) {}

  operator int() const { return index; }
  EEPtr &operator=(int in) { index = in; return *this; }

  bool operator!=(const EEPtr &ptr) const { return index != ptr.index; }
  EERef operator*() { return EERef(index); }

  EEPtr &operator++() { ++index; return *this; }
  EEPtr &operator--() { --index; return *this; }
  EEPtr operator++(int) { return EEPtr(index++); }
  EEPtr operator--(int) { return EEPtr(index--); }

  int index;
};

class EEPROMClass {
public:
  EERef operator[](const int idx) { return EERef(idx); }
  uint8_t read(int idx) { return at32_eeprom::read(idx); }
  void write(int idx, uint8_t val) { at32_eeprom::write(idx, val); }
  void update(int idx, uint8_t val) { at32_eeprom::write(idx, val); }

  uint16_t length() { return EEPROM_EMULATION_SIZE; }

  // AVR iterators. end() also commits buffered changes (the ESP end()).
  EEPtr begin() { return EEPtr(0); }
  EEPtr end() { at32_eeprom::commit(); return EEPtr(length()); }

  // ESP style: keep changes in RAM until commit(). The size is not used.
  bool begin(size_t size) { (void)size; at32_eeprom::setBuffered(); return true; }
  bool commit() { return at32_eeprom::commit(); }

  template <typename T> T &get(int idx, T &t) {
    at32_eeprom::getBytes(idx, reinterpret_cast<uint8_t *>(&t), sizeof(T));
    return t;
  }

  template <typename T> const T &put(int idx, const T &t) {
    at32_eeprom::putBytes(idx, reinterpret_cast<const uint8_t *>(&t), sizeof(T));
    return t;
  }
};

extern EEPROMClass EEPROM;

#endif
