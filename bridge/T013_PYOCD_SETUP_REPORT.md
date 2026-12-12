# T013 PYOCD_SETUP: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t013-pyocd-setup |
| Commits | see `git log --oneline --grep T013` |
| Pushed / merged | pushed and merged into main (Pieter approved both); CI green on branch and main |
| Build | CI: 6 compile jobs' steps green, no warnings outside sketches |
| Tests | no unit tests in this repo; the checks below |
| Model used | Sonnet 5.5 |
| Installs | pyocd 0.46.1 in throwaway venvs in the session scratchpad only |

## What was done
New `tools/pyocd_setup.sh` and `tools/make_pack.py`. Upload scripts take the newest `*.ram96.pack`,
print it, and point to the setup script. README and platform.txt no longer send anyone to the
AT32_STM32duino repo; the name is left only in the data-folder path and the comments explaining it.

## Checks
- 2.5.6 add-on folder: F403A 2.2.5 (IRAM1 0x18000 for AT32F403ACGU7) and F405 2.1.7 installed; second run changed nothing.
- V2.1.2 zip: 2.0.9 patched, byte-identical to the pack in real use; F405 skipped with a message.
- Single `.pack`, zip with a subfolder, no usable pack, unexpected IRAM1 size and wrong family: as expected.
- pyOCD lists `_at32f403acgu7` (2.0.9 and 2.2.5) and `at32f405cct7`. `sh -n` passes on all scripts.
- Hardware: ClockCheck written with the 2.2.5 pack (14336 bytes) ran at 240 MHz; Blink then written
  with the real setup (2.0.9). The real data folder is unchanged (file times, sizes, pack checksums).

## Deviations from the task
- Step 1 said to refuse a pack whose IRAM1 is not 0x38000. Artery's 2.2.5 already says 0x18000, so
  that would reject the current add-on. `make_pack.py` copies a 0x18000 pack unchanged, patches a
  0x38000 one and refuses every other value.
- README says `pyocd_setup.sh` is not in release 0.2.0 and arrives with the next one.
- Hardware uploads called the branch's `tools/pyocd_upload.sh` directly, on sketches compiled with the
  installed 0.2.0 core (no dev link made). Blink with 2.2.5 wrote nothing (already on the board).

## Failed commands
- `unzip -l Keil5_AT32MCU_AddOn_V2.1.2.zip`: found nothing. Cause: guessed path. Fix: the full path
  `../WeActStudio_WeActStudio.BlackPill/SDK/AddOn/Keil5_AT32MCU_AddOn_V2.1.2.zip`.

## Questions for Chat
None.

## For Pieter to check by hand
- The LED blinks (Blink is on the board).
- The script with the add-on zip as downloaded from Artery: only the unzipped folder, the old zip and a
  test zip were tried. A zip inside the download would not be opened.
- Not tested: Linux, and any F405 upload (no board yet).

## Suggested next task
Release 0.2.1 so Boards Manager users get `pyocd_setup.sh`; in the same task, make the F405 upload
script sort pack versions by number (it sorts by name, so 2.1.10 would lose to 2.1.7).
