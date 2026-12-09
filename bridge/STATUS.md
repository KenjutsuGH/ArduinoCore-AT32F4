# Bridge status: ArduinoCore-AT32F4 (KenjutsuGH fork)

States: READY -> IN PROGRESS -> DONE | PARTIAL | BLOCKED -> REVIEWED

| ID | Topic | State | Updated | Note |
| --- | --- | --- | --- | --- |
| T001 | CLOCK_FIX | REVIEWED | 2026-12-09 | Accepted. Verified on hardware at 240 and 72 MHz |
| T002 | POLISH_UPLOAD | DONE | 2026-12-09 | pyOCD and DFU methods verified on hardware; SPI divider rounds up |
| T003 | USB_CDC | READY | 2026-12-09 | Refs T002; run after T002 is reviewed |
