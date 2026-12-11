# T008 F405_DFU

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T007 |
| Model | sonnet, default effort |
| Branch | t008-f405-dfu |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
Add the **AT32 dfu-util (DFU bootloader)** upload method to the AT32F405 board, so a sketch can be
flashed over the board's USB-C port with no debug probe. COMPILE-ONLY: the board has not arrived,
so nothing is tested on hardware and the F403A must keep working exactly as now.

## Background (researched by Chat, not yet confirmed on hardware)
- The AT32F405 ROM bootloader enumerates as **2e3c:df11** ("Artery-Tech DFU in FS Mode"), the same
  ID as the F403A. Source: github.com/koendv/at32f405-uf2boot, which flashes a real F405 with
  `dfu-util -a 0 -d 2e3c:df11 --dfuse-address 0x08000000 -D file.bin`.
- DS_AT32F405_402 V2.03 Table 5 (in the WeAct board repo, Doc/): the bootloader serves OTGHS1 when a
  12 MHz HEXT is fitted, plus OTGFS1 (PA11/PA12) and USART1.
- WeAct schematic `WeAct-AT32F405CxTx_Coreboard_V10`: USB-C goes to the dedicated OTGHS1 pins
  (26/27), the crystal is 12 MHz, and the **KEY** button is wired to **BOOT0 (pin 44, PF11-BOOT0)**.
  So DFU mode is: hold KEY, tap RESET, release KEY.
- `tools/dfu_upload.sh` and the `AT32DFU` tool in platform.txt already do exactly this for the F403A
  (device 2e3c:df11, address 0x08000000, `:leave`).

## Read first
- `boards.txt` (F403A `upload_method.AT32DFU` lines, and the F405 block from line ~88)
- `platform.txt` (`tools.AT32DFU.*`)
- `tools/dfu_upload.sh`
- `README.md` sections "AT32 dfu-util (DFU bootloader)" and "AT32F405 board"

## Do
1. In `boards.txt`, add `AT32F405CoreBoard.menu.upload_method.AT32DFU` as the second upload method
   (pyOCD stays first and default), reusing the existing `AT32DFU` tool. Set
   `upload.maximum_size=262144` and `upload.maximum_data_size=98304`, as on the F405 pyOCD entry.
2. Replace the boards.txt comment that says there is no DFU method for the F405 with one line
   giving the ID, the USB-C/OTGHS1 port and the KEY = BOOT0 button.
3. Reuse `tools/dfu_upload.sh` unchanged in behaviour. Only reword its comments and the "no DFU
   device" error hint so they fit both boards, for example "Hold BOOT0 (the KEY button on the
   AT32F405 board), tap reset, release BOOT0". Do not add a second script.
4. README "AT32F405 board": replace the "no DFU method yet" text with the method, the button
   sequence, the `dfu-util -l` check for `[2e3c:df11]`, and a clear "not yet tested on hardware" note.
   Update the F403A-only wording in "AT32 dfu-util" only where it now reads wrong.

## Tests and checks
- Compile Blink for the F405 board with arduino-cli and the DFU method selected
  (`--board-options upload_method=AT32DFU`), and also with the default method. 0 warnings.
- Compile Blink and ClockCheck for the F403A BlackPill at 240 MHz: the .bin must be byte-identical
  to a build from main before this task (compare checksums, as in T007).
- `arduino-cli upload --dry-run` (or `--verbose` with no board connected) for the F405 with the
  DFU method: record the command line it would run, showing `dfu_upload.sh` and the F405 .bin.
- `sh -n tools/dfu_upload.sh` passes.

## Do not
- No change to the F403A board entries, clock code or USB code.
- No USB CDC for the F405 and no OTGHS PHY work: that is a later task.
- No release and no package index change.

## Done when
- The F405 board shows **AT32 dfu-util (DFU bootloader)** under Tools > Upload method.
- The dry-run shows the right command; the F403A images are unchanged; README describes the method.
