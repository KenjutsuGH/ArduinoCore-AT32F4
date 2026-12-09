# T002 POLISH_UPLOAD

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T001 |
| Model | sonnet, high effort |
| Branch | t002-polish-upload |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
Upload from the Arduino IDE to the AT32F403A BlackPill with this core on the M1, natively, and fix
the SPI clock rounding found in T001.

## Background
- AT32_STM32duino T004 set up pyOCD 0.46.1 in `~/Library/Application Support/AT32_STM32duino/pyocd-venv`
  and a patched Artery pack (SRAM 96 KB, 1 MB flash algorithm), target `_at32f403acgu7`. Read
  `../AT32_STM32duino/install.sh`, its `platform.local.txt` (tool `at32-pyocd`) and README for the
  exact paths and the command line that works. That IDE method is verified on hardware.
- This core's existing methods: "Artery DFU ISP" (Windows/Linux only; prints a message on macOS)
  and Artery OpenOCD (x86_64 binary from Pieter's ArteryOpenOCD_Arduino_Tools; Rosetta).

## Do
1. Add `tools/pyocd_upload.sh` to the core: finds pyOCD (the AT32_STM32duino venv first, then
   `pyocd` on PATH) and the patched pack, flashes `{build.path}/{build.project_name}.hex` with
   target `_at32f403acgu7`, and exits non-zero with a clear message ("run AT32_STM32duino/install.sh
   first") when either is missing. Quote every path (Application Support has a space).
2. `boards.txt` / `platform.txt`: upload method "AT32 pyOCD (ST-Link/DAPLink)" using that script.
   Make it the first (default) upload method on macOS if the IDE allows; otherwise just first in the
   list. Keep the other methods. No serial port must be required for it.
3. Add an "AT32 dfu-util (DFU bootloader)" method too, using a `dfu-util` found on PATH or the
   STM32 package's arm64 copy (`~/Library/Arduino15/packages/STMicroelectronics/tools/STM32Tools/*/macosx/dfu-util`),
   device `2e3c:df11`, address 0x08000000, `.bin` output (add the objcopy bin recipe if missing).
4. `SPIClass::setClock`: round the divider up so the SPI clock never exceeds the request.
5. README: both new methods, wiring note (ST-Link 3V3 only when USB is unplugged), DFU entry steps.

## Tests and checks
- Compile Blink at 240 and 72. Upload Blink and ClockCheck with the pyOCD method through the IDE
  path (`arduino-cli upload` is known to misbehave with STM32duino's `programmer.default`; this core
  has none, so try it and report). Hardware is wired if Pieter says so at the start; ask him.
- DFU: ask Pieter to put the board in DFU mode (hold BOOT0, tap NRST) before trying it.
- SPI: a short check that `setClock(4000000)` at 240 MHz picks a clock at or below 4 MHz (print the
  chosen prescaler, or read the SPI register over SWD).

## Do not
- No USB CDC work (T003). No AT32F405 work. No release, tag or package index change.

## Done when
- From the IDE, Upload with "AT32 pyOCD" flashes and runs Blink; DFU method works or the report says
  exactly why not; SPI rounding fixed.
