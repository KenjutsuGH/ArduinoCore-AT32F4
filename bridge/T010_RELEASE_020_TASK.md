# T010 RELEASE_020

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T005, T009 |
| Model | sonnet, high effort |
| Branch | t010-release-020 |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | ask: v0.2.0 as described below |

## Goal
Publish v0.2.0 as the first release of the new **KenjutsuGH** package (architecture **at32**), so
users install the community core from Boards Manager. It ships T006 to T009 and the AT32F405
board as a preview. CI then takes its toolchain from the new package.

## Background
- T005 is the model for the release mechanics (git archive asset, checksum, file:// install test,
  tag and GitHub release only after Pieter's yes). Follow it, with the changes below.
- Since v0.1.0 on main: T006 no linker warnings, T007 AT32F405 board (compile-only), T008 F405 DFU
  upload and the `upload.tool.default` fix, T009 KenjutsuGH:at32, LICENSE, NOTICE, CI, README.
- The F405 board has not been tested on hardware (board not delivered). It must be called a
  preview in the README and release notes, with what works and what is untested.
- The index today has one package, "WeActStudio" (arch at32f403a, 0.0.9 and 0.1.0, plus the tool
  entries). Existing installs must keep working.
- `.github/workflows/build.yml` installs `WeActStudio:at32f403a` from the index only to get gcc 13.2.1.

## Read first
- `bridge/T005_RELEASE_010_TASK.md` and its report
- `package_at32_index.json`, `platform.txt`, `boards.txt` line 6, `.github/workflows/build.yml`
- README sections on install, "Moving from the WeActStudio package" and "AT32F405 board"
- arduino-cli's package index specification (current docs)

## Do
1. `boards.txt`: rename `WeActStudioAT32F4.name` to `AT32F403ACGU7 BlackPill (WeAct)`, matching the
   F405 board's style. Keep the board ID `WeActStudioAT32F4` (changing it would change the FQBN and
   the `-DARDUINO_...` define). Update README text that quotes the old name.
2. `platform.txt` version 0.2.0. README "What's new in 0.2.0", and the F405 preview note.
3. Release archive as in T005 (git archive from the tag, one top-level folder, export-ignore for
   non-core files including `bridge/`, `images/`, `.github/`). Record SHA-256 and size.
4. `package_at32_index.json`: add a second package **KenjutsuGH** (maintainer KenjutsuGH,
   websiteURL the fork) with one platform: architecture `at32`, version 0.2.0, name
   "AT32 Boards (KenjutsuGH community core)", both board names, and its OWN tool entries (copy the
   gcc 13.2.1-1.1 entries for every host, Artery_ISP_Console and ArteryOpenOCD from the WeActStudio
   package with the same URLs and checksums) so it does not depend on the legacy package. Leave
   the WeActStudio package byte-for-byte as it is. Validate the JSON.
5. Install test as a user would, with the WeActStudio 0.1.0 Boards Manager install left in place:
   move the dev symlink `~/Documents/Arduino/hardware/KenjutsuGH/at32` aside (restore it at the end),
   install `KenjutsuGH:at32@0.2.0` from a `file://` index plus the local asset, compile F403A Blink and
   ClockCheck at 240 and 72 MHz and F405 Blink at 216 MHz. If the BlackPill and ST-Link are attached,
   upload Blink with pyOCD; otherwise say so. Confirm both packages are listed side by side. Remove
   the test install afterwards.
6. CI: switch the toolchain step to install `KenjutsuGH:at32` from the index. This only works once
   the new index is on main, so make it part of the merge, and check the run on main after the push.
7. Only after Pieter says yes: push, merge to main, tag `v0.2.0`, create the GitHub release with the
   asset and notes. Then check the raw index URL serves the new file, `arduino-cli core search at32`
   (with the index URL) lists KenjutsuGH:at32 0.2.0, and the CI run on main is green.

## Tests and checks
- Builds above, 0 warnings. F403A Blink and ClockCheck at 240 MHz `.bin` identical to a build from
  main before this task (the board rename must not change the image; if it does, report why).
- JSON validation; `arduino-cli core install` from file:// and from the live URL after the release.

## Do not
- No change to the WeActStudio package entries, the v0.0.9 or v0.1.0 tags or their assets.
- No code changes beyond the board name, version and CI step.
- Do not ship the pyOCD venv setup in the core (separate task).

## Done when
- v0.2.0 is released, installable as KenjutsuGH:at32 from the live index next to the old package.
- CI on main is green using the KenjutsuGH package.
