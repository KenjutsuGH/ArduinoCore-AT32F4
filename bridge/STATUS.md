# Bridge status: ArduinoCore-AT32F4 (KenjutsuGH fork)

States: READY -> IN PROGRESS -> DONE | PARTIAL | BLOCKED -> REVIEWED

| ID | Topic | State | Updated | Note |
| --- | --- | --- | --- | --- |
| T001 | CLOCK_FIX | REVIEWED | 2026-12-09 | Accepted. Verified on hardware at 240 and 72 MHz |
| T002 | POLISH_UPLOAD | REVIEWED | 2026-12-09 | Accepted. IDE Upload button with pyOCD confirmed by Pieter |
| T003 | USB_CDC | REVIEWED | 2026-12-09 | Accepted. 1 MB echo clean at all six speeds |
| T004 | PORT_NAME | DONE | 2026-12-09 | Refs T003. board list names the port; pyOCD upload works with and without -p |
