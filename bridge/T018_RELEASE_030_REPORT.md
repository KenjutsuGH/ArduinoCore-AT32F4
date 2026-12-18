# T018 RELEASE_030: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t018-release-030 (merged to main) |
| Commits | see `git log --oneline --grep T018` |
| Pushed / merged | branch, main and tag v0.3.0 pushed; merged to main (Pieter chose "Publish everything") |
| Release | https://github.com/KenjutsuGH/ArduinoCore-AT32F4/releases/tag/v0.3.0 |
| Build | 0 warnings, 0 errors (8 CI builds from the file-index install, from main and from the live install; SSD1306 and U8g2 examples) |
| Tests | no unit tests in this repo; install, upgrade, image and hardware checks below; CI green on the branch (2 runs) and on main (2 runs) |
| Model used | Sonnet 5.5, effort not visible to the session (header asked for high) |
| Installs | KenjutsuGH:at32 on this Mac upgraded from 0.2.1 to 0.3.0 from the live index |

## What was done
- `platform.txt` 0.3.0. README "What's new in 0.3.0" with "Changes that can affect sketches"; F405 preview note and pyOCD setup path say 0.3.0.
- Asset `ArduinoCore-AT32F4-0.3.0.zip`, 1043735 bytes, SHA-256 `63ec167897d010db7a597c2aff92c779d386a79a0575dad6e30d863137e61947`. Same contents as an archive of tag v0.3.0; the downloaded release asset matches.
- Index: KenjutsuGH 0.3.0 added after 0.2.1 (same boards and tools); only additions; older entries and WeActStudio untouched; valid JSON.
- Throwaway arduino-cli setup: installed 0.2.1, `core upgrade` to 0.3.0, uninstall, fresh install of 0.3.0 (zip served over HTTP on 127.0.0.1).
- The 8 CI `.bin` files from the installed 0.3.0 are byte-identical to builds of main, and so are those from the live install.
- Live: raw index identical to the repo, `core search at32` lists 0.3.0, `core upgrade` from 0.2.1 worked.

## Hardware (installed 0.3.0 package, BlackPill, ST-Link, OLED on PB6/PB7)
- ClockCheck 240 MHz uploaded with pyOCD; USB CDC enumerated; SCLK 240, APB1 and APB2 120 MHz, micros - millis 0 us, delayMicroseconds(10000) 10000 us, busy loop 66739 us (T001: 66675).
- I2CScanner: only 0x3C at 100 and 400 kHz, 125 x NACK, 0 errors.
- U8g2 HelloWorld: Pieter confirmed "Hello World!" on the OLED.
- Adafruit SSD1306: compiled only, as the task asked. Nothing F405 was run.

## Deviations from the task
- Publishing order as in T014: source commit, tag and release first, then the index commit, so CI never sees an index that points at a missing asset. The tag is on the first merge commit.
- The install test used a private arduino-cli setup instead of the machine's own; there was no dev link to move aside.

## Failed commands
- `python3 docs.py && git diff --stat && unzip -l <zip> | head -15 && ls -a`: passed 120 s and moved to the background after the listing printed; stopped by task id. Cause not found. Not resolved (nothing was lost; `git status` in its own call).
- `arduino-cli core upgrade` with a `file://` archive URL in the index: `unsupported protocol scheme "file"`. Cause: arduino-cli reads a `file://` index but cannot download an archive that way. Fix: `python3 -I -m http.server 8765 --bind 127.0.0.1 --directory <dist>` and an `http://127.0.0.1:8765/` URL.

## Questions for Chat
None.

## For Pieter to check by hand
- The board is running U8g2 HelloWorld.
- In Arduino IDE 2, restart it or refresh Boards Manager: KenjutsuGH shows 0.3.0 installed.
- `core upgrade` prints "Uninstalling ... tool is no more required" for the three KenjutsuGH tools; they are still on disk and complete.
- pyOCD on this Mac used the 2.0.9.ram96 pack, the newest in its data folder. It works; T013's 2.2.5 pack is not installed there.

## Suggested next task
F405 hardware checks once the board arrives; or fix `SPI.read()` waiting for ever when nothing was sent (T017).
