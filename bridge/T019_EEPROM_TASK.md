# T019 EEPROM

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T016 |
| Model | opus, high effort |
| Branch | t019-eeprom |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
A standard Arduino `EEPROM` library for the F403A BlackPill, emulated in flash, so sketches and
libraries that use `EEPROM.read/write/update/get/put/length`, `EEPROM[i]` and `EEPROM.begin()/commit()`
(ESP-style, as a no-op-compatible extra) work unchanged and keep data across resets and uploads.

## Background
- AT32F403ACGU7: 1 MB flash, two banks (bank 1 0x08000000 to 0x0807FFFF, bank 2 from 0x08080000),
  2 KB sectors (check the reference manual in this repo or Artery's docs; do not guess).
- The F403A linker script has `FLASH LENGTH = 1000K` (24 KB unused at the top), but boards.txt says
  `upload.maximum_size=1048576`. Settle this: reserve a documented area at the top of flash for EEPROM,
  make the linker and `maximum_size` agree, and make sure an upload never erases it (pyOCD and dfu-util
  erase only what they write? verify for both methods).
- Flash erase/program stalls the CPU when code runs from the same bank. Writing in bank 2 while running
  from bank 1 avoids stalls only if the sketch is smaller than 512 KB; say what you chose.
- USB CDC is interrupt driven; a long erase must not break the USB connection (test it).

## Read first
- The F403A flash driver in this repo (`at32f403a_407_flash.c/h`), the linker script, boards.txt
  upload sizes, `tools/pyocd_upload.sh` and `tools/dfu_upload.sh`
- How STM32duino's EEPROM emulation and its `EEPROM.h` API look (reference for the API, not code to copy)

## Do
1. Ask Pieter how much EEPROM he wants by default (suggest 1 KB like an Uno, or 4 KB) before coding.
2. Library `libraries/EEPROM` (library.properties, `architectures=at32`): RAM shadow of `length()`
   bytes, read from flash at first use, and a wear-aware write scheme (for example two 2 KB sectors
   with a valid marker, or a log-structured page) so `update()` of an unchanged byte never erases.
   Document how many writes a byte can take before wear matters.
3. Writes: `write`/`update`/`put` commit to flash straight away (AVR behaviour) unless the sketch
   called `EEPROM.begin(n)`, in which case they wait for `commit()` (ESP behaviour). Power loss during
   a commit must not lose both copies.
4. Linker and boards.txt: reserve the area, document it in the README (address, size), and keep
   images for sketches that do not use EEPROM byte-identical if possible (say if not).
5. F405 board: compile guard with a clear `#error` ("EEPROM is not supported on the AT32F405 board yet").
6. Examples: `eeprom_read`, `eeprom_write`, `eeprom_put_get`, `eeprom_clear` (adapted from the
   Arduino AVR examples' behaviour, written fresh), plus a test sketch kept out of the repo.

## Tests and checks
- Hardware: write, reset, read back; power-cycle (ask Pieter to unplug) and read back; re-upload Blink
  with pyOCD and with DFU and confirm the EEPROM data survives both; 10 000 `update()` calls on one byte
  with the same value cause no erase; a stress run of changing writes counts erases; USB CDC stays
  connected during commits; at 240 and 72 MHz.
- CI green, 0 warnings; the 8 CI images unchanged (or explained).

## Do not
- No change to Wire, SPI, USB or clocks. No release.

## Done when
- EEPROM examples work on the BlackPill and data survives reset, power loss and re-upload; CI green.
