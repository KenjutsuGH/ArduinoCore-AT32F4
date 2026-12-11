# Bridge status: ArduinoCore-AT32F4 (KenjutsuGH fork)

States: READY -> IN PROGRESS -> DONE | PARTIAL | BLOCKED -> REVIEWED

| ID | Topic | State | Updated | Note |
| --- | --- | --- | --- | --- |
| T001 | CLOCK_FIX | REVIEWED | 2026-12-09 | Accepted. Verified on hardware at 240 and 72 MHz |
| T002 | POLISH_UPLOAD | REVIEWED | 2026-12-09 | Accepted. IDE Upload button with pyOCD confirmed by Pieter |
| T003 | USB_CDC | REVIEWED | 2026-12-09 | Accepted. 1 MB echo clean at all six speeds |
| T004 | PORT_NAME | REVIEWED | 2026-12-09 | Accepted. Port named in board list; pushed |
| T005 | RELEASE_010 | REVIEWED | 2026-12-09 | Accepted. v0.1.0 public, installs from the index |
| T006 | LINKER_WARNINGS | DONE | 2026-12-11 | 0 linker warnings (dropped -u link, READONLY init/fini arrays); ClockCheck unchanged on hardware |
| T007 | F405_BASE | READY | 2026-12-09 | After T006 review; compile-only until the board arrives |
