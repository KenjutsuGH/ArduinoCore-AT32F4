# T015 WIRE_HW: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t015-wire-hw |
| Commits | see `git log --oneline --grep T015` |
| Pushed / merged | pushed and merged to main (header said ask; Pieter said yes to both); Build check green on the branch (run 50261812511) and on main (run 50261999638) |
| Build | 0 warnings, 0 errors (6 CI sketches + I2CScanner on F403A 240/72 MHz and F405, `--warnings all`; Wire.cpp also clean with `-Wextra -Wshadow`) |
| Tests | hardware: 26 of 26 checks PASS, 0 FAIL, in each of 3 runs (Wire 240 MHz, Wire 72 MHz, Wire2 72 MHz); I2CScanner OK at 240 and 72 MHz; 3 unplug runs, no hang |
| Model used | Opus 5.5 (header: opus, high effort) |
| Installs | none |

## What was done
- `Wire.h`/`Wire.cpp`: hardware `TwoWire : Stream` for the F403A (I2C1 PB6/PB7), `Wire2.cpp` (I2C2 PB10/PB11, own file so it links only when used). Polled master, RM 11.4.2 and Artery i2c_application.c sequences (1, 2, 3+ byte reads), 25 ms timeout on every wait, reset plus 9-pulse bus recovery after a timeout or bus error, `i2c_init()` reads APB1. AVR-style API incl. `requestFrom(addr, n, iaddr, isize, stop)`, codes 0 to 5, `BUFFER_LENGTH` 32, `WIRE_HAS_END`.
- Bit-bang master moved to `SoftWire.h/.cpp` (git rename, class renamed, logic unchanged, default pins PB6/PB7). F405: `TwoWire` is a thin subclass of `SoftWire`, so `Wire` behaves as before.
- `mcu_config.h`: `WIRE2_*` pins and `WIRE_TIMEOUT_MS` (F403A only). Example `02.Wire/I2CScanner`. README section "Wire (I2C)", F405 table row, clock line; NOTICE line.

## Hardware results (SSD1306 128x64 at 0x3C, module pull-ups)
- Scan: only 0x3C found, 125 x NACK (2), 0 errors; 14 to 15 ms at 100 kHz, 4 ms at 400 kHz.
- Round trip: display off/on commands, status byte read back (bit 6 0x43 off, 0x03 on); repeated start; reads of 1, 2, 3, 4, 7, 32 bytes, 40 clamped to 32; NACK on read 0; overflow returns 1. Patterns seen on the OLED.
- Timing (no analyser, 5 full frames): 97 to 99 kHz and 369 to 389 kHz effective SCL, gaps included; same at 72 and 240 MHz.
- Unplug (Wire 240 MHz, Wire2 72 MHz): every call returned 5 after 25 to 35 ms (a few 4 at plug moments), the display came back after replug; SDA-only unplug recovered on both buses. Steady state about 8950 (240 MHz) and 7845 (72 MHz) OLED transfers per second.
- SoftWire on the same pins (PB6/PB7 and PB10/PB11): probe, NACK, write and status read OK; `end()` then `begin()` OK.
- U8g2 HelloWorld (`U8G2_SSD1306_128X64_NONAME_F_HW_I2C`) showed "Hello World!" (needs a test-only `-fdata-sections`, see below).

## Images
- CI images (F403A Blink/ClockCheck 240 and 72, F405 Blink/ClockCheck405): byte-identical to main; none links Wire.
- F405 sketch that uses `Wire` (I2CScanner): 8556 bytes, main 8464. The 92 bytes are the `TwoWire : SoftWire` wrapper (extra vtable and constructor); same bit-bang code.

## Library compile check (Pieter's libraries folder)
- RTClib 2.1.4 `ds3231`: on main it fails on Wire (`end`, `write` and `requestFrom` signatures) and on SPI; now only the SPI errors remain (Adafruit BusIO 1.17.4 needs `BitOrder` and `SPIClass::transfer(buf, len)`). With test-only flags `-DSPI_INTERFACES_COUNT=0 -DARDUINO_ARCH_XMC` it compiles.
- Adafruit SSD1306 2.5.18: same BusIO SPI errors; it includes SPI itself, so no workaround. Not compiled.
- U8g2 2.36.19 `HelloWorld` (HW I2C): compiles, links only with `-fdata-sections` (without it 13 MB of fonts overflow flash, also on main). Ran on hardware.

## Deviations from the task
- README has no separate F403A feature list; I added the "Wire (I2C)" section and updated the clock line and the F405 table row.
- `requestFrom(..., sendStop=false)` is accepted but a read always ends with STOP (documented). Write without STOP plus read gives the repeated start that register reads need.
- `endTransmission()` also returns 1 (too long for the buffer, nothing sent), the Arduino code the task list left out.
- Compiles and uploads used a private arduino-cli config in the scratchpad (its own sketchbook linking this checkout), because the dev link was absent and a link in `~/Documents/Arduino` would hide the installed 0.2.1 in the IDE.
- CI only builds `01.Basics`, so I2CScanner is not in CI (not asked for); built locally for all three boards.

## Failed commands
- `grep -n 'I2C' system/Drivers/*/inc/at32f403a_407.h`: `zsh: no matches found`. Cause: unquoted glob on a path that does not exist (the header is under `system/Drivers/Firmware/inc`). Fix: `git ls-files | grep -i i2c` first, then the real path.
- `python3 -c "..."` rename of `TwoWire` to `SoftWire`: `AssertionError: left`. Cause: replacing `TwoWire::` left the constructor and destructor names (`SoftWire::TwoWire`). Fix: drop the instance line, then replace every `TwoWire`.
- `diff <SDK zip header> <repo header>`: every line differed. Cause: CRLF in the repo copy. Fix: compare after `tr -d '\r'`.

## Questions for Chat
None.

## For Pieter to check by hand
- Nothing left for Wire; all hardware checks above were done with you. The OLED wires are on PB10/PB11.

## Suggested next task
Make Adafruit BusIO libraries and U8g2 build: add `BitOrder` and `SPIClass::transfer(buf, len)` to SPI, add `-fdata-sections` to the compile flags (changes every image), and add I2CScanner to CI.
