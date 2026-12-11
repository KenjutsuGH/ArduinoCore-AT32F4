# T008 F405_DFU: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t008-f405-dfu |
| Commits | see `git log --oneline --grep T008` |
| Pushed / merged | branch pushed, merged to main (`T008: merge t008-f405-dfu`), main pushed; header said ask, Pieter said yes to both. No release |
| Build | F405 Blink, default method and AT32DFU: 0 warnings. F403A Blink and ClockCheck at 240 MHz: 0 warnings, `.bin` byte-identical to main |
| Tests | no test suite; compile, checksum and dry-run checks below; no hardware (board not here) |
| Model used | sonnet (Sonnet 5.5), default effort |
| Installs | none |

## What was done
- `boards.txt`: F405 menu entry **AT32 dfu-util (DFU bootloader)**, second after pyOCD (still the default, shown by `arduino-cli board details`), tool `AT32DFU`, 262144 / 98304 bytes. The old "no DFU method" comment is now two lines: ID 2e3c:df11, USB-C on OTGHS1, KEY = BOOT0.
- `tools/dfu_upload.sh`: behaviour unchanged; only the header comment and the "no DFU device" hint now name both boards ("Hold BOOT0 (the KEY button on the AT32F405 board), tap reset, release BOOT0"). `sh -n` passes.
- README "AT32F405 board": both upload methods, the KEY/RESET sequence, the `dfu-util -l` check for `[2e3c:df11]`, and a "Not yet tested on hardware" note naming the source of the ID. "AT32 dfu-util": the BOOT0/NRST steps are now marked as the F403A's, with a pointer to the F405 section.
- Dry-runs (`arduino-cli upload --dry-run --verbose`): F405 DFU runs `sh ".../tools/dfu_upload.sh" ".../Blink.ino.bin"` (the same with `-p /dev/null`); F405 pyOCD runs `pyocd_upload_f405.sh ... Blink.ino.hex`; F403A DFU unchanged.
- F403A SHA-256 before and after: Blink `e914780d...`, ClockCheck `7cba8aee...`, compared with `cmp`.

## Deviations from the task
- Each F405 upload entry also needs `upload.tool.default=<tool>`. Without it both the new DFU entry and T007's pyOCD entry stop with `Property 'upload.tool.default' is undefined` (or `upload.tool.serial` with a port). arduino-cli derives that key from `upload.tool` for the F403A board (`--show-properties=expanded`), but not for the F405 board, which has none of the F403A's legacy `vid.0`/`pid.0` keys. Pieter agreed to fixing the pyOCD entry in this task (one line); a boards.txt comment says why the key is there.

## Failed commands
- `arduino-cli upload --dry-run --verbose -b WeActStudio:at32f403a:AT32F405CoreBoard:upload_method=AT32DFU ...`: `Error during Upload: Property 'upload.tool.default' is undefined`. Cause: a board without legacy `vid`/`pid` keys gets no `upload.tool.default` derived from `upload.tool`. Fix: add `<board>.menu.upload_method.<m>.upload.tool.default=<tool>` to boards.txt.

## Questions for Chat
None.

## For Pieter to check by hand
- When the board arrives: hold KEY, tap RESET, release KEY; `dfu-util -l` lists `[2e3c:df11]`. Then upload Blink with **AT32 dfu-util**: the LED on PC13 blinks and the board leaves DFU mode on its own.
- In the IDE, Tools > Upload method for "AT32F405CCT7 CoreBoard (WeAct)" shows both methods, pyOCD ticked.

## Suggested next task
After the hardware check: USB CDC on OTGHS1 for the F405 (the T007 stage-2 list).
