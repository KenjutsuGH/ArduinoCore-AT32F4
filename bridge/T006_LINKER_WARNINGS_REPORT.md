# T006 LINKER_WARNINGS: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t006-linker-warnings |
| Commits | see `git log --oneline --grep T006` |
| Pushed / merged | branch pushed, merged to main (`T006: merge t006-linker-warnings`), main pushed; header said ask, Pieter said yes to both. No release |
| Build | 8 of 8 compiles (Blink and ClockCheck, 240 and 72 MHz, USB CDC and None), 0 warnings in the full verbose output (was 2 each) |
| Tests | no test suite; hardware check below (final code) |
| Model used | sonnet (Sonnet 5.5), default effort |
| Installs | none |

## What was done
- `_link` warning: `compiler.combine.flags` forced `-u link`, which pulled newlib's `link()`, `_link_r()` and the nosys `_link` stub (the one carrying the warning) into every image. Nothing in the core, the variant or the examples calls `link()`. Dropped `-u link` from `platform.txt`. A sketch that does call `link()` still gets the warning, which is right.
- RWX warning: `.init_array` and `.fini_array` input sections are writable (`WA`), so ld 2.41 put a writable section in the FLASH LOAD segment and flagged it `RWE`. Added the `READONLY` keyword (GNU ld 2.38+) to `.preinit_array`, `.init_array` and `.fini_array` in `AT32F403AxG_FLASH.ld`. Flash segment is now `R E` in all 8 builds; RAM segments unchanged. No warning is hidden (`--no-warn-rwx-segments` not used).

## Before and after
- `READONLY` alone (old `-u link` flags kept): `.bin` byte-identical to before for Blink 240 CDC, ClockCheck 240 None and ClockCheck 72 CDC.
- Map and symbol diff (Blink 240 CDC, ClockCheck 240 None): only `libc_a-syslink.o` (`link`, 16 B), `libc_a-linkr.o` (`_link_r`, 36 B) and `libnosys.a(link.o)` (`_link`, 16 B) removed. `.text` 68 bytes shorter, everything after it moves down.
- IDE sizes, flash / RAM bytes (same at 240 and 72 MHz):

| Sketch | Before | After |
| --- | --- | --- |
| Blink, CDC | 12136 / 2544 | 12068 / 2544 |
| Blink, None | 5364 / 580 | 5296 / 580 |
| ClockCheck, CDC | 14420 / 2580 | 14352 / 2580 |
| ClockCheck, None | 9216 / 1864 | 9148 / 1864 |

  `arm-none-eabi-size` now counts the 12 bytes of init/fini arrays as text instead of data; they were always in flash.

## Hardware (ST-Link SWD, ClockCheck USB CDC at 240 MHz)
Old build flashed and read first, then the new build. Same output: clocks 240 / 120 / 120 / 15 MHz, PLL HEXT x30, micros - millis 0 us OK, busy loop 66737 us, 8.0 cycles per pass, one line per second. Only differences are timing noise: cycles / 5 s 240.000 against 239.999 MHz, `delayMicroseconds(10000)` 10007 us (old, a USB interrupt in the window) against 10000 us (new, as in T001), and the millis offset set by when the host opened the port.

## Deviations from the task
None. Note: `READONLY` needs GNU ld 2.38 or later. 0.1.0 depends on gcc 13.2.1 (ld 2.41). gcc 11.2.1 is not installed here, so not tested with it; the 0.0.9 release ships its own old linker script and is not affected.

## Failed commands
- A `for` loop of three `arduino-cli compile ... --build-path $S/ro/<id> > $S/ro/<id>.log` builds: first one `no such file or directory` for the log. Cause: the `ro` folder did not exist yet (my `mkdir` ran only after the first failure). Fix: reran that build once the folder existed.

## Questions for Chat
None.

## For Pieter to check by hand
- The board now runs the new ClockCheck (CDC, 240 MHz). Optionally build any sketch in the IDE and check the output pane shows no linker warnings.

## Suggested next task
None from this task (T007 F405_BASE is next; its linker script should get the same `READONLY` lines).
