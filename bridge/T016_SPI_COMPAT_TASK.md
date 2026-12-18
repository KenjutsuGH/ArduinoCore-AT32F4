# T016 SPI_COMPAT

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T015 |
| Model | sonnet, high effort |
| Branch | t016-spi-compat |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
Popular display and sensor libraries build and run on the BlackPill: Adafruit SSD1306 and RTClib
(through Adafruit BusIO) and U8g2. Add the missing standard SPI API and per-data-section linking,
and put the I2C scanner in CI.

## Background (from T015's report)
- Adafruit BusIO 1.17.4 fails on this core's SPI: it needs the `BitOrder` type (Arduino API:
  `enum BitOrder { LSBFIRST = 0, MSBFIRST = 1 };` on most cores) and
  `SPIClass::transfer(void *buf, size_t count)`. Today `SPI.h` defines `MSBFIRST` as a macro (line ~35),
  `setBitOrder(uint16_t)`, `transfer(uint8_t)` and `transfer16`.
- U8g2 2.36.19 links only with `-fdata-sections` (without it, unused fonts fill the flash, also on main).
  `platform.txt` lines 24 and 25 have `-ffunction-sections` but not `-fdata-sections`; the link already
  uses `--gc-sections`.
- CI (`.github/workflows/build.yml`) builds only `01.Basics`; `02.Wire/I2CScanner` was added in T015.
- Pieter's libraries folder has Adafruit SSD1306 2.5.18, RTClib 2.1.4, Adafruit BusIO 1.17.4, U8g2
  2.36.19 (T015). His SSD1306 OLED (0x3C) is now on PB10/PB11 (Wire2). Hardware Wire is I2C1 PB6/PB7.

## Read first
- `cores/arduino/SPI.h`, `SPI.cpp` (both series), `platform.txt` compiler flags, the workflow
- How STM32duino or ArduinoCore-API declares `BitOrder` and `transfer(void*, size_t)`, so the
  signatures match what libraries expect (check Adafruit BusIO's own `#if` lists for this core's
  `ARDUINO_ARCH_*`; this platform has no `ARDUINO_ARCH_*` define today, see what BusIO assumes then)

## Do
1. SPI (both series): `BitOrder` enum with `LSBFIRST` and `MSBFIRST` as values (remove the macros
   without breaking existing uses), `setBitOrder(BitOrder)` (keep a compatible overload if needed),
   `transfer(void *buf, size_t count)` in place (full duplex, buffer overwritten with received bytes),
   and `SPISettings(uint32_t, BitOrder, uint8_t)` if missing. Check `pinMode`/`shiftOut` callers that use
   `MSBFIRST` still compile.
2. Decide with evidence whether the platform should define `ARDUINO_ARCH_AT32` (helps libraries pick
   code paths). If you add it, check BusIO and U8g2 still compile and say what changed.
3. `platform.txt`: add `-fdata-sections` to the C and C++ flags. This changes every image: report old
   and new sizes for the six CI builds, and re-run ClockCheck on the BlackPill at 240 MHz to confirm
   nothing behaves differently (USB CDC still enumerates, clock numbers unchanged).
4. CI: also build `02.Wire/I2CScanner` for both boards.
5. Hardware, with the OLED on Wire2 or moved back to PB6/PB7 (ask Pieter which): Adafruit SSD1306
   `ssd1306_128x64_i2c` example (address 0x3C) and U8g2 HelloWorld show on the display. RTClib `ds3231`
   compile only (no RTC). If Pieter has an SPI device, test it; otherwise a loopback (MOSI to MISO jumper)
   test of `transfer(buf, len)` at a few clock settings.
6. README: note the SPI additions and that Adafruit and U8g2 libraries are tested.

## Tests and checks
- 0 warnings; CI green; image size table (old vs new) in the report.
- List each library example and whether it compiled and ran.

## Do not
- No SPI DMA, no SPI slave, no change to clocks, USB or Wire behaviour. No release.

## Done when
- Adafruit SSD1306 and U8g2 examples run on the OLED; RTClib compiles; SPI loopback passes;
  ClockCheck unchanged on hardware; CI green with I2CScanner.
