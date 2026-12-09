# T005 RELEASE_010: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t005-release-010 (merged to main) |
| Commits | see `git log --oneline --grep T005` |
| Pushed / merged | branch pushed, merged to main, main and tag v0.1.0 pushed (Pieter chose "Publish everything") |
| Release | https://github.com/KenjutsuGH/ArduinoCore-AT32F4/releases/tag/v0.1.0 |
| Build | Blink and ClockCheck at 240 and 72 MHz (USB CDC) compiled from the installed package, 0 errors; only the 2 known linker warnings (T006) |
| Tests | no unit tests in this repo; install test and compile checks below |
| Model used | Sonnet 5.5, effort not visible to the session (header asked for high) |
| Installs | none on the machine (arduino-cli installed the test package and removed it again) |

## What was done
- `platform.txt` 0.1.0. README "What's new in 0.1.0", with the exact pyOCD prerequisites (pyocd 0.46.1 plus the SRAM-patched Artery pack).
- `.gitattributes` `export-ignore`: `bridge/`, `images/`, `.gitignore`, `.gitattributes` and `package_at32_index.json` (the index holds the archive's own checksum, so it cannot be inside it).
- Release zip from `git archive`, one top-level folder `ArduinoCore-AT32F4-0.1.0/`: 568932 bytes, SHA-256 `caa00f8634fd919b92b9362e7aa654aac4059a346675872970b4d1194a70e053`. Hosted as the release asset. A zip built from the tag has identical contents (`diff -r`); the downloaded asset matches size and SHA-256.
- Index: 0.1.0 entry added, 0.0.9 entry untouched. Mac toolchain hosts fixed: `arm64-apple-darwin` now has the arm64 build and `x86_64-apple-darwin` the x64 build, for both gcc 11.2.1-1.2 (new x64 URL, size and SHA-256 from xPack's `.sha` file) and the new gcc 13.2.1-1.1 (all four hosts, checksums from xPack's `.sha` files). Valid JSON. Spec read: arduino-cli 1.6 package index spec.
- Toolchain decision: 0.1.0 depends on gcc 13.2.1-1.1. Evidence: Blink and ClockCheck compile with both (13.2.1: 12136 / 2544 and 14420 / 2580 flash / RAM; 11.2.1: 12164 / 2252 and 14448 / 2288, and no linker warnings). T001 to T004, including the hardware checks (clock, 1 MB USB echo), ran on 13.2.1 only, so it is the toolchain the shipped binaries were tested with. 13.2.1 costs about 290 bytes more RAM and the two linker warnings, which T006 targets.
- Install test (local test index, URL of the 0.1.0 zip pointed at 127.0.0.1): installed with checksums verified, compiled from the package's own gcc 13.2.1, uploaded Blink with the pyOCD method (ST-Link B55B5A1A...; the flash was mostly identical, 1 sector rewritten).
- Public check: raw index URL serves the new file (identical to the repo copy); `arduino-cli core install WeActStudio:at32f403a@0.1.0` from it installed all four packages and compiled Blink (240 MHz) and ClockCheck (72 MHz). Test install removed, dev symlink restored and verified.

## Deviations from the task
- Release order was asset first, then main push, so the public index never pointed at a missing zip.
- The 0.0.9 platform entry is untouched, but the shared 11.2.1 tool entry now has correct Mac hosts, which also fixes 0.0.9 on Intel Macs. 0.0.9 was not install-tested.

## Failed commands
- `git commit ... && cat ... && ls ... && cat COMMAND_ERRORS.md` (one chained call at the start): passed 120 s and moved to the background, although the commit and output completed. Cause unknown. Fix: read the task file and the log with their own calls. Not resolved.

## Questions for Chat
None.

## For Pieter to check by hand
- In Arduino IDE 2, the Boards Manager shows 0.1.0 for "AT32" with the public URL added. Your dev symlink in the sketchbook overrides an installed copy of the same name, so test the install with the symlink moved aside.
- The pyOCD upload method does not work straight after a Boards Manager install: `AT32_STM32duino` is a local repo with no remote, so other users cannot run its `install.sh`. The README gives the manual steps.

## Suggested next task
Ship `make_pack.py` plus a small setup script inside this core (or publish AT32_STM32duino) so the pyOCD method works after a Boards Manager install.
