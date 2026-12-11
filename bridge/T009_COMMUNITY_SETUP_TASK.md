# T009 COMMUNITY_SETUP

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T005, T008 |
| Model | sonnet, high effort |
| Branch | t009-community-setup |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
Turn the fork into a clearly separate community core: its own packager name **KenjutsuGH** and
architecture **at32** (so a board's FQBN becomes `KenjutsuGH:at32:<board>`), a LICENSE and NOTICE,
a GitHub Actions compile check for both boards, and a README written for a community core.
No release in this task: the new package entry in the index ships with the next release.

## Background
- Pieter chose the packager name KenjutsuGH (2026-12-11). The architecture moves from `at32f403a`
  to `at32` in the same step because the core now holds two chip families (F403A and F405), and
  changing the packager already changes every FQBN once. Do both together so users switch only once.
- Today: `package_at32_index.json` package "WeActStudio" (maintainer WeActStudio, architecture
  at32f403a, releases 0.0.9 and 0.1.0); `platform.txt` name "WeActStudio AT32F403A Boards";
  dev install = symlink `~/Documents/Arduino/hardware/WeActStudio/at32f403a` -> this repo.
- The repo has no LICENSE file. Files in `cores/arduino` from the Arduino core carry LGPL-2.1
  headers (for example `itoa.c`, `Client.h`). Artery's BSP under `system/` carries Artery's own
  copyright notice, which allows use, copying and distribution with Artery MCUs. WeAct's original
  core states no licence.
- `compiler.path={runtime.tools.xpack-arm-none-eabi-gcc.path}/bin/` in platform.txt.

## Read first
- `package_at32_index.json`, `platform.txt` (name, version, tool paths), `boards.txt` header
- `README.md` (install section from line ~60, AT32F405 section)
- `tools/*.sh` and any file that names `at32f403a` or `WeActStudio` as a path or packager
  (`grep -rn -e at32f403a -e WeActStudio --exclude-dir=bridge --exclude-dir=.git .`)
- One LGPL header in `cores/arduino` and one Artery header in `system/*/Drivers/Firmware/src`

## Do
1. `platform.txt`: `name=AT32 Boards (KenjutsuGH community core)`. Keep `version=0.1.0` (the
   release task bumps it).
2. Replace every path or packager reference to `WeActStudio/at32f403a` (scripts, README, comments)
   with `KenjutsuGH/at32`. Board IDs and menu entries stay as they are. Do not rename chip names
   such as `AT32F403A` in code, variants or defines.
3. Dev install: move the symlink to `~/Documents/Arduino/hardware/KenjutsuGH/at32` (create the
   folder) and remove the old `WeActStudio/at32f403a` symlink and its empty parent folder. Ask Pieter
   before removing anything outside the repo. Confirm with `arduino-cli board listall | grep -i at32`
   that both boards show as `KenjutsuGH:at32:...` and the old IDs are gone.
4. `package_at32_index.json`: leave the existing "WeActStudio" package exactly as it is, so current
   installs keep working. Add a short "Next release" note in the README instead; do not add an
   empty KenjutsuGH package.
5. `LICENSE`: the full LGPL-2.1 text (GNU's official text, unchanged). `NOTICE`: one short section
   per component: Arduino core files (LGPL-2.1, copyright as in their headers); Artery BSP and
   firmware library under `system/` (Artery's licence, quote its permission sentence and
   disclaimer); WeAct Studio's original core (no licence stated upstream, used with credit, link
   to github.com/WeActStudio/ArduinoCore-AT32F4); changes since the fork (LGPL-2.1, Pieter Kruger /
   KenjutsuGH). Do not change any file header.
6. `.github/workflows/build.yml`: on push and pull request, ubuntu-latest, install arduino-cli,
   provide gcc 13.2.1 the same way a Boards Manager install does (read how `compiler.path` resolves
   and pick the simplest reliable way, for example installing the current WeActStudio core from the
   index to get the toolchain, then using the checkout as `hardware/KenjutsuGH/at32`). Compile
   Blink and ClockCheck for the F403A at 240 and 72 MHz, and Blink and ClockCheck405 for the F405
   at 216 MHz. Fail on any compiler warning in core files.
7. README: a short opening that says this is a maintained community core for WeAct's AT32F403A
   BlackPill and AT32F405 CoreBoard, based on WeAct's original core, with a CI badge. A "Moving
   from the WeActStudio package" note: the next release installs as **KenjutsuGH**; remove the old
   platform in Boards Manager after installing the new one, and reselect the board.

## Tests and checks
- Local: compile the same five builds as the CI job with the new dev install. F403A Blink and
  ClockCheck at 240 MHz `.bin` byte-identical to main before this task (the `-DARDUINO_...` and
  packager names must not change the image; if they do, report why).
- `sh -n` on every changed script.
- Validate the workflow YAML (`python3 -c "import yaml,sys; yaml.safe_load(open(sys.argv[1]))"`
  or `actionlint` if installed; do not install it).
- The CI run itself happens after the push: if Pieter says yes to the push, report the run's
  result with `gh run list` (or say it could not be read).

## Do not
- No release, no version bump, no new package entry in the index.
- No change to clock, USB, upload method or variant code.
- No change to any copyright or licence header in existing files.

## Done when
- Both boards build locally and in CI as `KenjutsuGH:at32:...`; F403A images unchanged.
- LICENSE, NOTICE, workflow and README changes are committed; the old dev symlink is gone (with
  Pieter's OK).
