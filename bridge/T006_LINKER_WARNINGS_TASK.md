# T006 LINKER_WARNINGS

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T005 |
| Model | sonnet, default effort |
| Branch | t006-linker-warnings |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
Every build links without the two known warnings: newlib's `_link is not implemented and will always
fail`, and `has a LOAD segment with RWX permissions`.

## Do
1. Find the cause of each. Leads: `compiler.combine.flags` in `platform.txt` forces `-u link`
   (and other syscalls) into the link; the linker script
   `variants/AT32F403ACGU7/linker_scripts/AT32F403AxG_FLASH.ld` may put code and writable data in one
   segment. Prefer a real fix (drop the `-u link`, or provide a stub; correct section/segment layout)
   over hiding the warning with `--no-warn-rwx-segments`. If only hiding is safe, say why.
2. Compare the map file and the ELF program headers before and after; the image content must not
   change except where intended. Report flash/RAM sizes before and after.

## Tests and checks
- Compile Blink and ClockCheck at 240 and 72 MHz, USB CDC and None: 0 warnings in the full output.
- On hardware: upload ClockCheck (CDC) at 240 and check it prints as before.

## Do not
- No release in this task (the next release can carry it). No F405 work.

## Done when
- 0 linker warnings, ClockCheck unchanged on hardware.
