# Bridge status: ArduinoCore-AT32F4 (KenjutsuGH fork)

States: READY -> IN PROGRESS -> DONE | PARTIAL | BLOCKED -> REVIEWED

| ID | Topic | State | Updated | Note |
| --- | --- | --- | --- | --- |
| T001 | CLOCK_FIX | REVIEWED | 2026-12-09 | Accepted. Verified on hardware at 240 and 72 MHz |
| T002 | POLISH_UPLOAD | REVIEWED | 2026-12-09 | Accepted. IDE Upload button with pyOCD confirmed by Pieter |
| T003 | USB_CDC | REVIEWED | 2026-12-09 | Accepted. 1 MB echo clean at all six speeds |
| T004 | PORT_NAME | REVIEWED | 2026-12-09 | Accepted. Port named in board list; pushed |
| T005 | RELEASE_010 | REVIEWED | 2026-12-09 | Accepted. v0.1.0 public, installs from the index |
| T006 | LINKER_WARNINGS | REVIEWED | 2026-12-11 | Accepted. 0 linker warnings; ClockCheck unchanged |
| T007 | F405_BASE | REVIEWED | 2026-12-11 | Accepted. Compile-only; hardware checks when the board arrives |
| T008 | F405_DFU | DONE | 2026-12-11 | F405 DFU method added (compile-only); dry-run runs dfu_upload.sh; upload.tool.default added so pyOCD and DFU both run; F403A images byte-identical |
