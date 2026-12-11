# T010 RELEASE_020: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t010-release-020 (merged to main) |
| Commits | see `git log --oneline --grep T010` |
| Pushed / merged | tag v0.2.0, main and the branch pushed; merged to main (Pieter chose "Publish everything") |
| Release | https://github.com/KenjutsuGH/ArduinoCore-AT32F4/releases/tag/v0.2.0 |
| Build | 0 warnings, 0 errors in every build (dev, file:// install, live install) |
| Tests | no unit tests in this repo; compile, image and install checks below; CI on main green |
| Model used | Sonnet 5.5, effort not visible to the session (header asked for high) |
| Installs | none on the machine (test installs of KenjutsuGH:at32 removed, dev link restored) |

## What was done
- `boards.txt`: BlackPill named `AT32F403ACGU7 BlackPill (WeAct)`, ID `WeActStudioAT32F4` kept. `platform.txt` 0.2.0. `.gitattributes`: `.github/` export-ignore. README: "What's new in 0.2.0", the move section now says 0.2.0 is out, install steps name the new platform and boards, the port name, and a preview note on the F405 (compiles, nothing run on a board, what is untested).
- Images: F403A Blink and ClockCheck 240 MHz `.bin` byte-identical before and after the rename (`e914780d...`, `7cba8aee...`, as in T008), and identical again from the file:// and live installs.
- Asset `ArduinoCore-AT32F4-0.2.0.zip` from `git archive`, one folder `ArduinoCore-AT32F4-0.2.0/`, 1026367 bytes, SHA-256 `3cff25db7a89432d83ced0d0879252e5d0577e117379e1557f5e74c8da14a634`. A zip from tag v0.2.0 has the same contents (`diff -r`); the downloaded release asset matches size and SHA-256.
- Index: package KenjutsuGH (platform at32 0.2.0, both boards, own copies of gcc 13.2.1-1.1, Artery_ISP_Console 0.0.1, ArteryOpenOCD 0.1100.220911). Added by a script that appends text only; the WeActStudio bytes are unchanged (diff is additions only). Valid JSON. Spec read: arduino-cli 1.6 package index spec.
- Install test (dev link aside, WeActStudio 0.1.0 left in place, file:// index, zip served from 127.0.0.1): installed with checksum check; F403A Blink and ClockCheck at 240 and 72 MHz and F405 Blink 216 MHz compiled from the package and its own gcc. `core search` and `board listall` show both packages side by side; WeActStudio Blink still compiles. Blink uploaded with pyOCD from the installed package (ST-Link, 7 sectors erased, 13312 bytes programmed).
- CI installs `KenjutsuGH:at32`. Live checks: raw index identical to main; `core search at32` lists KenjutsuGH:at32 0.2.0; live install downloaded the zip from GitHub, F403A and F405 Blink compiled. CI: branch run green, main run green on re-run (see deviations).

## Deviations from the task
- The spec says third-party vendors "should use a single package"; the task asked for a second one so old installs keep working. Done as the task says.
- Main's first CI run failed: raw.githubusercontent.com caches for 5 minutes (`max-age=300`) and served the old index, so `KenjutsuGH:at32` was "not found". Re-run once the URL served the new file: green. The tag push also started a run (workflow is `on: push`), which failed the same way because main was not pushed yet; that red run stays on the tag.

## Failed commands
- `arduino-cli core search at32` / `core install KenjutsuGH:at32@0.2.0` with the live URL: `Platform 'KenjutsuGH:at32@0.2.0' not found`, although the downloaded index held the package. Cause: arduino-cli 1.6 hides an indexed platform while the sketchbook has a copy with the same ID (the dev link `hardware/KenjutsuGH/at32`). Fix: move the link aside, then install.
- `for f in "... Blink" ...; do set -- $f; arduino-cli compile ... $2` in zsh: `main file missing from sketch: .../01.Basics/01.Basics.ino`. Cause: zsh does not word-split `$f`. Fix: one explicit compile command per build.

## Questions for Chat
None.

## For Pieter to check by hand
- The BlackPill now runs the v0.2.0 Blink (uploaded by this task): PC13 LED blinking. Re-flash whatever sketch you had on it.
- In Arduino IDE 2: Boards Manager lists "AT32 Boards (KenjutsuGH community core)" 0.2.0. With the dev link in the sketchbook the IDE will not offer it (see Failed commands); move the link aside to try the real install.

## Suggested next task
README development-install note that the link hides the Boards Manager release, and limit the CI workflow to branches so tag pushes do not start a run that reads a stale index.
