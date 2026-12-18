# T016 SPI_COMPAT: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t016-spi-compat |
| Commits | see `git log --oneline --grep T016` |
| Pushed / merged | pushed and merged to main (header said ask; Pieter said yes to both); Build check green on the branch (run 50265591006) and on main (run 50265731139) |
| Build | 0 warnings, 0 errors (the workflow's 8 builds, run locally after the last change and in CI; six of them also with `--warnings all`) |
| Tests | hardware: SPI loopback 207 passed, 0 failed; ClockCheck 240 MHz unchanged; I2CScanner finds 0x3C; Adafruit SSD1306 and U8g2 examples confirmed on the OLED by Pieter |
| Model used | Sonnet 5.5 (header: sonnet, high effort) |
| Installs | none |

## What was done
- `BitOrder` enum in `Arduino.h` (replaces the two macros); `setBitOrder` and `SPISettings` take the enum or a number.
- `SPIClass::transfer(void *buf, size_t count)`: full duplex, in place, one frame in flight.
- `platform.txt`: `-fdata-sections` and `-DARDUINO_ARCH_{build.arch}` (C and C++).
- CI also builds `02.Wire/I2CScanner` for both boards. README: "SPI" and "Libraries" sections.

## ARDUINO_ARCH_AT32: added
Standard Arduino platforms define it. With only the define added, ClockCheck 240 and F405 Blink are byte-identical to before. No installed library mentions `ARDUINO_ARCH_AT32`, and BusIO and U8g2 compile with it.

## Image sizes (flash / RAM bytes, old -> new)
| Build | Flash | RAM |
| --- | --- | --- |
| F403A Blink 240 and 72 | 12068 -> 12112 | 2544 -> 2508 |
| F403A ClockCheck 240 and 72 | 14352 -> 14440 | 2580 -> 2544 |
| F405 Blink 216 | 4608 -> 4616 | 444 -> 444 |
| F405 ClockCheck405 216 | 7860 -> 7868 | 760 -> 760 |

## Library examples (F403A 240 MHz, OLED on `Wire` PB6/PB7)
- Adafruit SSD1306 `ssd1306_128x64_i2c` (address changed to 0x3C): compiled, ran. `ssd1306_128x64_spi`: compiled only.
- U8g2 `full_buffer/HelloWorld`: HW I2C compiled, ran; 4-wire HW SPI compiled only.
- RTClib `ds3231`: compiled only (no RTC).

## SPI loopback (jumper PA7 to PA6)
1, 4, 15, 30 MHz requested, modes 0 to 3, both bit orders, 1 to 1024 bytes, after `write()`, count 0. Controls: with MOSI held low or high the buffer read all 0x00 or 0xFF. PA6 follows weak pulls, so MISO is not driven. 1024 bytes: 8738, 2279, 743, 488 us.

## Deviations from the task
- `Arduino.h` now includes `<math.h>`: Adafruit GFX failed on `sin`/`cos` without it. CI images unchanged by it.
  Side effect (tested): a sketch with a global named `y1` (also likely `y0`, `j0`, `yn`) no longer compiles, as `math.h` declares them.
- `LSBFIRST`/`MSBFIRST` are no longer macros, so `#ifdef MSBFIRST` is now false. A header that defines them itself before `Arduino.h` would break.

## Failed commands
- `ls /private/tmp/claude-501/*/scratchpad`: `zsh: no matches found`. Cause: unquoted glob (already in the log). Fix: use the full path.
- `arduino-cli compile` of the SSD1306 examples: `'sin' was not declared in this scope`. Cause: no `<math.h>` in `Arduino.h`. Fix: added the include.

## Questions for Chat
None.

## For Pieter to check by hand
- Remove the PA7 to PA6 jumper. The OLED is now on PB6/PB7, and the board is running U8g2 HelloWorld.

## Suggested next task
`endTransaction()` switches SPI off, so a later `transfer()` never returns (old behaviour, not on AVR); keep SPI enabled.
