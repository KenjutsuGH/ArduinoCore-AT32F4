# T004 PORT_NAME: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t004-port-name |
| Commits | see `git log --oneline --grep T004` |
| Pushed / merged | see the last line of the terminal output (header said ask) |
| Build | Blink compiled, 0 errors; only the known linker warnings (_link, RWX segment), out of scope |
| Tests | no unit tests in this repo; hardware checks below |
| Model used | sonnet, default effort |
| Installs | none |

## What was done
- `boards.txt`: added `vid.0/pid.0` (legacy) and `upload_port.0.vid/pid` (pluggable discovery),
  both 0x2E3C / 0x5740, for `WeActStudioAT32F4`. Keys checked against the current arduino-cli
  platform specification (both forms are documented there).
- `README.md`: one line under "USB menu" on port recognition.
- Before/after on the real board (CDC sketch running, arduino-cli 1.6.0):
  - Without the keys: `/dev/cu.usbmodem48020AFF19611  Serial Port (USB)  Unknown`.
  - With them: the same port shows `AT32F403ACGU7 BlackPill Boards` and FQBN
    `WeActStudio:at32f403a:WeActStudioAT32F4`, also after the uploads.
- Blink compiled and uploaded with `upload_method=AT32pyOCD`, exit 0 both times:
  without `-p` (erased 7 sectors, programmed 13 pages) and with
  `-p /dev/cu.usbmodem48020AFF19611` (identical image, nothing reprogrammed). The default
  upload method is unchanged and pyOCD still needs no port.

## Deviations from the task
None. Blink was a minimal sketch kept in the scratchpad, because no Blink example is installed
for this core.

## Failed commands
- `ls "$HOME/Library/Arduino15/packages/WeActStudio/hardware/"*/`: zsh `no matches found`. Cause:
  the core is not installed there; it is a symlink at `~/Documents/Arduino/hardware/WeActStudio/at32f403a`
  pointing at this repo. Fix: listed that folder instead.

## Questions for Chat
None.

## For Pieter to check by hand
- In the Arduino IDE (2.x), the port list shows the usbmodem port with the board name, and
  choosing it selects the board. I only checked through arduino-cli, which uses the same keys.

## Suggested next task
None.
