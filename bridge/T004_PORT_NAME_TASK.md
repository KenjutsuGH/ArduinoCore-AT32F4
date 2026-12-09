# T004 PORT_NAME

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T003 |
| Model | sonnet, default effort |
| Branch | t004-port-name |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
The Arduino IDE recognises the BlackPill's USB CDC port (2E3C:5740) and names it
"AT32F403ACGU7 BlackPill Boards" in the port list and the board selector.

## Do
1. In `boards.txt`, add both forms of board identification for `WeActStudioAT32F4`:
   legacy `vid.0=0x2E3C` / `pid.0=0x5740`, and the pluggable-discovery form
   `upload_port.0.vid=0x2E3C` / `upload_port.0.pid=0x5740`. Check the current Arduino platform
   specification (arduino-cli docs) for the exact keys before writing them.
2. Check that this does not change the default upload method (pyOCD needs no port) and that a
   build without a port still uploads.
3. README: one line on port recognition.

## Tests and checks
- `arduino-cli board list` with the board plugged in (CDC sketch running) shows the board name and
  FQBN for the usbmodem port.
- Compile Blink; upload it with the pyOCD method through `arduino-cli upload` with and without `-p`.

## Do not
- No other changes (linker warnings, F405, release are separate).

## Done when
- `arduino-cli board list` names the board on its port, and uploads still work.
