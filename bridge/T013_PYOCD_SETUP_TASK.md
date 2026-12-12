# T013 PYOCD_SETUP

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T002, T007, T010 |
| Model | sonnet, high effort |
| Branch | t013-pyocd-setup |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no (ships with the next release) |

## Goal
The README, platform.txt and both pyOCD upload scripts tell users to run `AT32_STM32duino/install.sh`,
which is Pieter's local helper repo: it is not on GitHub, so nobody else can follow those steps.
Ship the pyOCD setup inside this core as `tools/pyocd_setup.sh`, so a Boards Manager user can make
the pyOCD method work for both boards from files in the installed core.

## Background
- Reference only (read, do not change): `../AT32_STM32duino/install.sh` function `install_pyocd`
  and `../AT32_STM32duino/pyocd/make_pack.py` (patches the F403A pack's IRAM1 from 0x38000 to
  0x18000; the chip has 96 KB out of reset, and pyOCD faults on the first flash write without it).
- Data folder in use today on Pieter's Mac and shared with the STM32duino variant:
  `~/Library/Application Support/AT32_STM32duino/` with `pyocd-venv/` and `packs/`. Keep this
  folder name and layout so existing setups keep working; only stop calling it a repo.
- Packs: F403A needs the patched `ArteryTek.AT32F403A_407_DFP.<v>.pack` (2.0.9 tested; the newest
  Keil5 AT32MCU AddOn V2.5.6 has 2.2.5). F405 uses `ArteryTek.AT32F402_405_DFP.<v>.pack` unpatched
  (2.1.7: AT32F405CCT7 IRAM1 is 0x19800, correct). Pieter has the V2.5.6 add-on unzipped at
  `../Keil5_AT32MCU_AddOn_V2/`, and the old V2.1.2 zip is in
  `../WeActStudio_WeActStudio.BlackPill/SDK/AddOn/`.
- Users get the add-on from Artery's AT32F405 or AT32F403A product page, Resource > Pack, "2_Keil 5".

## Read first
- `tools/pyocd_upload.sh`, `tools/pyocd_upload_f405.sh`, platform.txt pyOCD lines
- README sections that name AT32_STM32duino (`grep -n AT32_STM32duino README.md`)
- The two reference files above

## Do
1. Add `tools/make_pack.py` (same logic as the reference, with a short header saying where it came
   from). It must refuse, with a clear message, a pack whose AT32F403ACGU7 entry it cannot find or
   whose IRAM1 line is not 0x38000, instead of writing a wrong copy.
2. Add `tools/pyocd_setup.sh` (POSIX sh, macOS and Linux): takes one argument, a Keil5 AT32MCU
   add-on zip, an unzipped add-on folder or a single .pack. It creates the venv with pyocd 0.46.1
   if missing, extracts the newest F403A_407 pack and writes the patched copy, copies the newest
   F402_405 pack unchanged, and ends with `pyocd --version` and a list of what is in `packs/`. It
   skips a family it cannot find, with a message, rather than failing the rest. Safe to run twice.
3. Upload scripts: change their hints to "Run tools/pyocd_setup.sh <Keil5 add-on> first" (with the
   real path for an installed core in the README, not in the script). If `pyocd_upload.sh` only
   accepts the exact `2.0.9.ram96` file name, make it take the newest patched F403A pack instead
   (keep 2.0.9 working). Add a comment that explains the folder name.
4. README: replace every AT32_STM32duino repo reference with the new setup: where to download
   the add-on (Artery product page, Resource > Pack, "2_Keil 5"), the one command to run (for a
   Boards Manager install on macOS:
   `sh ~/Library/Arduino15/packages/KenjutsuGH/hardware/at32/<version>/tools/pyocd_setup.sh <add-on>`),
   and the same for the dev install. One short sentence may say the data folder keeps its older
   name. The pyOCD notes in "What's new" sections may stay as history, but must not point to a repo.
5. platform.txt comment: same update.

## Tests and checks
- Run `tools/pyocd_setup.sh ../Keil5_AT32MCU_AddOn_V2` against a throwaway data folder (add an
  environment override, for example `AT32_PYOCD_HOME`, if the scripts do not have one; the upload
  scripts already read a default home, so reuse that variable). Check: venv works, patched F403A
  2.2.5 pack has IRAM1 0x18000 for AT32F403ACGU7, F405 pack copied, second run changes nothing.
- Also run it on the old V2.1.2 zip (F403A only, F405 skipped with a message).
- With Pieter's real data folder untouched: if the BlackPill and ST-Link are attached, upload Blink
  with pyOCD using a pack made from 2.2.5 (via the override), then confirm the real setup still works.
  If no hardware is attached, say so.
- `sh -n` on all scripts; CI green after the push; `grep -rn AT32_STM32duino` outside `bridge/`
  only finds the data-folder path and the explaining comment.

## Do not
- Do not change anything in `../AT32_STM32duino` or Pieter's real data folder.
- No release, no index change, no version bump.
- Do not download anything from Artery's site; use the local add-on copies.

## Done when
- A Boards Manager user can set up pyOCD from the README and files in the core alone.
- No README, script or platform.txt text sends users to the AT32_STM32duino repo.
