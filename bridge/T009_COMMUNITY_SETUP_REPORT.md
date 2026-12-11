# T009 COMMUNITY_SETUP: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t009-community-setup |
| Commits | see `git log --oneline --grep T009` |
| Pushed / merged | pushed and merged to main (header said ask; Pieter said yes); CI green |
| Build | 6 of 6 builds compile as `KenjutsuGH:at32:...`, 0 warnings, 0 errors |
| Tests | 6 builds passed, 0 failed; 6 of 6 `.bin` byte-identical to the pre-task builds |
| Model used | sonnet (Sonnet 5.5); effort as launched |
| Installs | none |

## What was done
- `platform.txt`: `name=AT32 Boards (KenjutsuGH community core)`, version stays 0.1.0.
- `README.md`: new opening (community core for both boards, based on WeAct's core, CI badge,
  FQBN form), "Moving from the WeActStudio package" note with the "Next release" line, and every
  `WeActStudio:at32f403a` / `hardware/WeActStudio/at32f403a` reference now `KenjutsuGH:at32`.
  No script under `tools/` named the packager or arch, so none changed.
- `LICENSE`: GNU's official LGPL-2.1 text (gnu.org `lgpl-2.1.txt`, unchanged). `NOTICE`: per component.
- `.github/workflows/build.yml`: ubuntu-latest, `arduino/setup-arduino-cli@v2`, installs
  `WeActStudio:at32f403a` from the index for the 13.2.1-1.1 toolchain, links the checkout as
  `hardware/KenjutsuGH/at32`, compiles the six builds, fails on any `warning:` line not from the sketch.
- Dev install: `~/Documents/Arduino/hardware/KenjutsuGH/at32` created; old `WeActStudio/at32f403a`
  link and its empty folder removed (Pieter said yes). `board listall` shows both boards as
  `KenjutsuGH:at32:...`; the only old ID left is `WeActStudio:at32f403a:WeActStudioAT32F4`
  from the Boards Manager 0.1.0 install in `~/Library/Arduino15` (left alone).

## Checks
- Builds (old FQBN before the task, new FQBN after the last code change): F403A Blink and ClockCheck
  at 240 and 72 MHz, F405 Blink and ClockCheck405 at 216 MHz. All six images identical
  (the platform has no `ARDUINO_ARCH_*` define, and `-DARDUINO_{build.board}` uses the unchanged board names).
- `sh -n`: all four `.sh` files pass (none changed). YAML: `yaml.safe_load` passes; actionlint not installed.
- Include-name case check (Linux is case-sensitive): 0 mismatches. CI warning filter tested on sample logs.

## Deviations from the task
- The task says "five builds"; its list is six (4 x F403A, 2 x F405). All six run locally and in CI.
- `NOTICE` has two extra sections the task did not list, because the files exist: MIT-licensed core
  files (`_VIFEXTech`, LeafLabs, Bjoern Hartmann headers) and Arm CMSIS headers (Apache-2.0).
- CI warning gate counts every warning outside the sketch folder (core, variants, libraries, linker),
  which is a little wider than "core files". A first filter on `/sketch/` was wrong (gcc reports sketch
  warnings against the sketch's own path); fixed before the commit.

## Failed commands
None.

## Questions for Chat
None.

## For Pieter to check by hand
- After the push: the Build badge on GitHub, and the first CI run (see below).
- In the IDE: Tools > Reload Board Data; boards now appear under "AT32 Boards (KenjutsuGH community core)".

## Suggested next task
Release 0.2.0 with a KenjutsuGH package entry (arch at32) in the index; consider adding the Apache-2.0 text for CMSIS.

## Push and CI
Pieter said push and merge. Branch pushed, merged into main (`T009: merge t009-community-setup`),
main pushed. `gh run list --workflow build.yml`: run 48742928550 (branch) success in 33 s,
run 48742942314 (main) success in 39 s. CI listed both boards as `KenjutsuGH:at32:...`; the six
"Sketch uses" sizes match the local builds (12068, 14352, 4608, 7860 bytes); no warnings or errors.
