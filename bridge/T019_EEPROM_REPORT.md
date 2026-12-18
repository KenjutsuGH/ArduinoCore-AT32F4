# T019 EEPROM: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t019-eeprom |
| Commits | see `git log --oneline --grep T019` |
| Pushed / merged | pushed and merged to main (header ask; Pieter said yes to both, merge after green CI) |
| CI | green on the work commit (run 50298655590, 8 builds) |
| Build | 0 warnings: 4 examples at 240 and 72 MHz; 8 CI images byte-identical to main; F405 stops at the `#error` |
| Tests | hardware, final code, 240 and 72 MHz: every check below passed, 0 failed |
| Model used | opus (Opus 5.5), effort as launched |
| Installs | none |

## What was done
- Pieter chose 4 KB and the existing 24 KB gap. `libraries/EEPROM`: AVR API plus ESP `begin(n)`/`commit()`; F405 `#error`.
- Area 0x080FA000 to 0x080FFFFF (bank 2): three 8 KB pages, each holding a header, a 4 KB snapshot and a 1022-entry log (address, value, group flags, CRC-8). The header is written last; groups apply only when complete, so a write, `put()` or `commit()` is all or nothing. Blank sectors are never erased.
- boards.txt `maximum_size` 1048576 -> 1024000 (5 F403A methods), matching the linker's 1000K; comments in both. README "EEPROM" section. Examples `eeprom_read`, `eeprom_write`, `eeprom_put_get`, `eeprom_clear`.
- Sector size 2 KB, taken from Artery's `AT32F403A_1024.FLM` (pack 2.2.5); the DFU bootloader reports `512*2Kg`. The 1000K linker length came unchanged from WeAct's original, with no stated reason.

## Hardware results (final code)
- Write, reset, read: OK (CRC32 of contents equal before and after each reset). Power cycle (Pieter unplugged): CRC unchanged.
- Re-upload Blink, pyOCD (erases 7 sectors) and dfu-util: the 24 KB area was byte-identical over SWD each time, and EETest read the data back.
- 10 000 `update()` calls with the same value: 0 log entries, 0 page writes.
- Stress, 20 000 changing writes: 240 MHz 20 page writes, 72 MHz 19 (matches 1022 entries per page). Ordinary write 31 us (240) / 90 us (72); page move up to 115 / 129 ms (about 25 ms per sector erased).
- `millis()` matched the cycle counter within 1 ms through every page move. USB echo traffic during the stress: 59 136 (240) and 216 064 (72) bytes echoed, all intact.
- Simulated power loss: a group with no last entry was ignored after reset; a spare page with a sequence number but no magic word was ignored, then reused correctly. All 4 examples ran as described.

## Deviations from the task
- Wear is documented as 3066 byte changes per sector erase. The endurance figure is not in the repo, and the datasheet fetch failed, so the README points to the datasheet instead of quoting a number.
- `EEPROM.end()` is the AVR iterator and also commits (ESP `end()`). `begin(n)` keeps the size at 4096. Buffered mode stays on once begun.
- After the first hardware pass, the change map was made word-based (writes 248 -> 31 us). Every check above was rerun after that.

## Failed commands
- `sed -i '' 's/...upload_method\.[A-Za-z]*\.upload.../'` on boards.txt: changed only 3 of 5 lines (names with digits). Fix: `[A-Za-z0-9]*`.
- web-fetch of the AT32F403A datasheet PDF (macrogroup.ru mirror): HTTP 404. Not resolved.
- `python3 -I eet.py ... r ...` (scratchpad host script): `SerialException: Device not configured`, because the reset dropped the port before END arrived. Fix: catch the exception after `r`.
- `sh ex_hw.sh eeprom_read 4 | head -8`: `BrokenPipeError` in the monitor script. Fix: `2>/dev/null` and `sed -n`.

## Questions for Chat
None.

## For Pieter to check by hand
- Look up the flash endurance (erase cycles) in Artery's AT32F403A datasheet; times 3066 gives the total byte changes.
- In the IDE: File > Examples > EEPROM lists the four examples.

## Notes
- Test sketch and host script (outside the repo, temporary): `/private/tmp/claude-501/s/731069120288/scratchpad/sk/EETest/EETest.ino`, `/private/tmp/claude-501/s/731069120288/scratchpad/eet.py`.
- At 72 MHz, under full echo load, one ordinary write took over 2 ms (20 slow writes, 19 page moves). Cause not found.
- OpenOCD and Artery ISP were not tested (the ISP is not available on macOS; OpenOCD is not installed).

## Suggested next task
Add `EEPROM/eeprom_put_get` (F403A) to the CI compile list, and fill in the endurance figure once known.
