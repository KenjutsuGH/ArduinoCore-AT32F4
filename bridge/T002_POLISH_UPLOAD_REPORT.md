# T002 POLISH_UPLOAD: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t002-polish-upload |
| Commits | see `git log --oneline --grep T002` |
| Pushed / merged | pushed and merged to main (`T002: merge t002-polish-upload`); header said ask, Pieter said yes to both |
| Build | 8 of 8 compiles OK (Blink and ClockCheck at 240 and 72 MHz on the final tree, plus Blink with each new method, a DFU build and the SPI check sketch); 0 warnings from touched files, same 2 linker warnings as before (newlib `_link`, RWX LOAD segment) |
| Tests | no test suite; hardware checks below |
| Model used | sonnet (Sonnet 5.5), high effort as launched |
| Installs | none |

## What was done
- `tools/pyocd_upload.sh`: finds pyOCD (AT32_STM32duino venv, then PATH) and the patched ram96 pack, flashes the `.hex` for `_at32f403acgu7`. A missing pyOCD or pack gives "Run AT32_STM32duino/install.sh first." and exit 1. All paths quoted. `AT32_PYOCD_HOME` overrides the folder.
- `tools/dfu_upload.sh`: finds dfu-util (PATH, then the STM32 package copy, which is arm64), checks that `2e3c:df11` is present, flashes the `.bin` at 0x08000000 with `:leave`.
- `boards.txt`: "AT32 pyOCD (ST-Link/DAPLink)" is the first (default) method, "AT32 dfu-util (DFU bootloader)" second, the three old methods kept. `platform.txt`: tools `AT32PyOCD` and `AT32DFU` (upload and program recipes, so `arduino-cli upload` works without a port) and a `recipe.objcopy.bin.pattern`.
- `SPIClass::setClock`: the divider now rounds up to the next power of two, capped at /1024.
- README: both methods, setup, wiring note (3V3 only with USB unplugged), DFU entry steps, SPI change.

## Hardware results (ST-Link wired, then board in DFU mode)
- pyOCD: `arduino-cli upload` (1.6.0) worked for Blink and ClockCheck with no `program.pattern` error, because this core defines that recipe. Blink toggled PC13 (sampled over SWD). ClockCheck at 240 MHz read back 239999999 cycles/s, micros minus millis 0, `delayMicroseconds(10000)` 10000 us, busy loop 66675 us.
- DFU: Blink uploaded with the DFU method (5760 bytes, erase and download done, leave sent) and toggles PC13. The earlier image did not toggle it, so this is the new flash.
- SPI at 240 MHz (APB2 = 120 MHz), read from SPI1 CTRL1/CTRL2: 4 MHz gives /32 = 3.75 MHz (was /16 = 7.5 MHz); 8 MHz /16; 60 and 120 MHz /2; 3.75 MHz exact /32; 3750001 Hz /32; 1000 Hz and 1 Hz /1024.

## Deviations from the task
- The DFU method uses a script (`tools/dfu_upload.sh`) instead of calling dfu-util directly, to find the binary and give a clear message. It drops `-Z 1024` and `-R` that the AT32_STM32duino method has: `:leave` does the reset.
- STATUS went to IN PROGRESS together with the branch creation, as the skill says.

## Failed commands
None. (The error-path runs of the two scripts failed on purpose.)

## Questions for Chat
None.

## For Pieter to check by hand
- Arduino IDE: Tools > Reload Board Data, confirm Upload method lists pyOCD first, then dfu-util, and that Upload from the IDE button flashes (the command line path was tested, not the button).
- The board is in normal run mode with Blink; the ST-Link 3V3 wire is unplugged. Replug it only with USB-C unplugged.
- A dev-install note: `dfu-util` prints `dfuERROR ... firmware is corrupt` at the start and recovers; it is harmless.

## Suggested next task
T003 USB_CDC (already queued).
