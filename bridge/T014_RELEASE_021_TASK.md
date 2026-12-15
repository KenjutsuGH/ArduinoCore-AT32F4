# T014 RELEASE_021

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T010, T013 |
| Model | sonnet, high effort |
| Branch | t014-release-021 |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | ask: v0.2.1 as described below |

## Goal
Release v0.2.1 of the KenjutsuGH:at32 package so Boards Manager users get `tools/pyocd_setup.sh`
(T013), with one small fix: the F405 upload script must pick the newest pack by version number.

## Background
- T010 is the model for the release mechanics: git archive asset, SHA-256 and size, file:// install
  test with the dev link moved aside, then tag and GitHub release only after Pieter's yes, then live
  checks. Since T011, CI reads the index from the checkout and runs on branches and pull requests only.
- Since v0.2.0 on main: T011 CI fixes, T012 README screenshots, T013 pyOCD setup in the core.
- `tools/pyocd_upload_f405.sh` line ~42 takes the last `ArteryTek.AT32F402_405_DFP.*.pack` in glob
  (name) order, so 2.1.10 would lose to 2.1.7. `tools/pyocd_upload.sh` already sorts numerically
  (`sort -t. -k3,3n -k4,4n -k5,5n`). `pyocd_setup.sh` compares versions in Python.
- README line ~145 says `pyocd_setup.sh` is not in 0.2.0 and comes with the next release.
- The F405 has still not arrived: it stays a preview.

## Read first
- `bridge/T010_RELEASE_020_TASK.md` and its report
- `tools/pyocd_upload_f405.sh`, `tools/pyocd_upload.sh` (pack selection)
- README: "What's new in 0.2.0", the pyOCD setup section, the AT32F405 preview note
- `package_at32_index.json` (KenjutsuGH package)

## Do
1. `pyocd_upload_f405.sh`: choose the pack with the highest version number, the same way as
   `pyocd_upload.sh`. Test with dummy files 2.1.7, 2.1.10 and 2.2.0 in a throwaway folder (via the
   existing home override): 2.2.0 wins; with only 2.1.7 and 2.1.10, 2.1.10 wins.
2. `platform.txt` version 0.2.1. README: "What's new in 0.2.1" (pyOCD setup script, F405 pack
   choice), the "not part of release 0.2.0" sentence changed to say it ships from 0.2.1, and the
   Boards Manager command path showing `0.2.1`. Keep the F405 preview note (update the version in it).
3. Release archive and index as in T010: add a 0.2.1 platform entry to the KenjutsuGH package (same
   tool dependencies as 0.2.0), keep 0.2.0. WeActStudio package untouched. Validate the JSON.
4. Install test as in T010 (dev link aside, file:// index): install 0.2.1, compile F403A Blink and
   ClockCheck at 240 and 72 MHz and F405 Blink at 216 MHz; check that the installed core contains
   `tools/pyocd_setup.sh` and `tools/make_pack.py` and that `sh .../tools/pyocd_setup.sh` with a
   throwaway home and `../Keil5_AT32MCU_AddOn_V2` works from the installed copy. If the BlackPill and
   ST-Link are attached, upload Blink with pyOCD from the installed package; otherwise say so.
   Also check that upgrading from an installed 0.2.0 to 0.2.1 works (`core upgrade`).
5. Only after Pieter says yes: push, merge, tag `v0.2.1`, GitHub release with the asset and notes,
   then the live checks (raw index, `core search`, live install) and CI on main green.

## Tests and checks
- All builds 0 warnings. F403A Blink and ClockCheck 240 MHz `.bin` identical to main before this task.
- `sh -n` on the changed script.

## Do not
- No other code changes. No change to the WeActStudio package, older tags or assets.
- No F405 hardware claims in the notes.

## Done when
- v0.2.1 is live and installs from Boards Manager; the installed core can run pyocd_setup.sh.
- CI on main green.
