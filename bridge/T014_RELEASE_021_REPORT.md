# T014 RELEASE_021: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t014-release-021 (merged to main) |
| Commits | see `git log --oneline --grep T014` |
| Pushed / merged | branch, main and tag v0.2.1 pushed; merged to main (Pieter chose "Publish everything") |
| Release | https://github.com/KenjutsuGH/ArduinoCore-AT32F4/releases/tag/v0.2.1 |
| Build | 0 warnings, 0 errors in every build (installed from file-served asset, and from the live index) |
| Tests | no unit tests in this repo; `sh -n` on the changed script OK; pack-choice test, builds and installs below; CI green on the branch (2 runs) and on main (2 runs) |
| Model used | Sonnet 5.5, effort not visible to the session (header asked for high) |
| Installs | none on the machine beyond the core itself: KenjutsuGH:at32 0.2.0 was upgraded to 0.2.1 (now installed from the live index) |

## What was done
- `tools/pyocd_upload_f405.sh` now takes the highest pack version (`sort -t. -k3,3n -k4,4n -k5,5n`, as `pyocd_upload.sh`). Test with dummy packs and a stub `pyocd` in a throwaway home: 2.1.7 + 2.1.10 + 2.2.0 chose 2.2.0; 2.1.7 + 2.1.10 chose 2.1.10; an empty folder gives the old error, exit 1.
- `platform.txt` 0.2.1. README: "What's new in 0.2.1", the "not part of release 0.2.0" sentence now says it ships from 0.2.1, the Boards Manager command shows `0.2.1` (the README had a `<version>` placeholder, no literal 0.2.0 path), F405 preview note says 0.2.1.
- Asset `ArduinoCore-AT32F4-0.2.1.zip` from `git archive`, one folder, 1031054 bytes, SHA-256 `49ee862a9ea4f1735e2827f0f3edf43cbcf1ea2d0f2ecfd2d96024572c94932f`. A zip from tag v0.2.1 has the same contents (`diff -r`); the downloaded release asset matches size and SHA-256.
- Index: KenjutsuGH 0.2.1 platform added after 0.2.0 (same boards and tool dependencies); diff is 38 added lines, none removed; WeActStudio package untouched; valid JSON.
- Images: F403A Blink and ClockCheck at 240 and 72 MHz and F405 Blink at 216 MHz, built from the installed 0.2.0 (baseline), the file-served 0.2.1 install and the live 0.2.1 install: all `.bin` byte-identical (240 MHz: `e914780d...`, `7cba8aee...`, as in T010).
- `core upgrade KenjutsuGH:at32` from 0.2.0 to 0.2.1 worked (checksum verified, tools still present afterwards). The installed core holds `tools/pyocd_setup.sh` and `tools/make_pack.py`; `sh .../0.2.1/tools/pyocd_setup.sh ../Keil5_AT32MCU_AddOn_V2` with a throwaway home installed pyOCD 0.46.1 and the 2.2.5, 2.2.5.ram96 and 2.1.7 packs, exit 0.
- Hardware: BlackPill and ST-Link were attached. `arduino-cli upload` with the pyOCD method from the installed 0.2.1 ran `pyocd_upload.sh` and succeeded, but the board already held the same Blink image from T010, so pyOCD reported 13312 bytes identical and wrote nothing. Nothing F405 was run.
- Live checks: raw index identical to main; `core search at32` lists KenjutsuGH:at32 0.2.1; live install downloaded the zip from GitHub and the five builds above passed.

## Deviations from the task
- Order of publishing changed on purpose: CI reads the index from the checkout, so an index entry pushed before the release asset exists would make CI fail on a 404. I pushed the source commit first (CI green), then tag and release, then the index commit (CI green), then merged each to main. The tag is on the first merge commit; the archive does not depend on the index (export-ignored).

## Failed commands
- `python3 - <<E ... x['size']` (index inspection): `KeyError: 'size'`. Cause: tool entries have no `size` key. Fix: grep the file instead, then read the keys that exist.
- `ls -t ~/Library/Arduino15 | head -8`: `invalid value ... for '--time <FIELD>'`. Cause: `ls` here is not the BSD one. Not resolved; I skipped it (not needed).

## Questions for Chat
None.

## For Pieter to check by hand
- This Mac now has KenjutsuGH:at32 0.2.1 installed from the live index (it had 0.2.0).
- In Arduino IDE 2, Boards Manager should offer 0.2.1 as an update for 0.2.0 users.

## Suggested next task
F405 hardware checks and the "preview" wording, once the board arrives.
