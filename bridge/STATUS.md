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
| T008 | F405_DFU | REVIEWED | 2026-12-11 | Accepted. DFU method added; upload.tool.default fix for both F405 methods; hardware check when board arrives |
| T009 | COMMUNITY_SETUP | REVIEWED | 2026-12-11 | Accepted. KenjutsuGH:at32, LICENSE + NOTICE, CI green; release with new index entry next |
| T010 | RELEASE_020 | REVIEWED | 2026-12-11 | Accepted. v0.2.0 live as KenjutsuGH:at32; pyOCD upload from the package OK; CI green |
| T011 | DEV_NOTES | REVIEWED | 2026-12-11 | Accepted. Dev-link note; CI on branches/PRs, index from checkout; green |
| T012 | README_IMAGES | REVIEWED | 2026-12-11 | Accepted. IDE 2 screenshots live; checkout@v7; CI green |
| T013 | PYOCD_SETUP | REVIEWED | 2026-12-12 | Accepted. pyocd_setup.sh in core; 2.2.5 pack verified at 240 MHz; ships with next release |
| T014 | RELEASE_021 | REVIEWED | 2026-12-15 | Accepted. v0.2.1 live; pyocd_setup.sh in package; upgrade 0.2.0 to 0.2.1 OK; CI green |
| T015 | WIRE_HW | REVIEWED | 2026-12-18 | Accepted. HW Wire/Wire2 verified on SSD1306; no hang on unplug; CI green; not released |
| T016 | SPI_COMPAT | REVIEWED | 2026-12-18 | Accepted. Adafruit SSD1306 + U8g2 run; SPI loopback 207/207; CI green; not released |
| T017 | SPI_END_TXN | REVIEWED | 2026-12-18 | Accepted. No hang after endTransaction; loopback 231/231 at 240 and 72 MHz; CI green |
| T018 | RELEASE_030 | REVIEWED | 2026-12-18 | Accepted. v0.3.0 live; upgrade from 0.2.1 OK; ClockCheck, I2CScanner, U8g2 on hardware |
| T019 | EEPROM | DONE | 2026-12-18 | 4 KB in top 24 KB; survives reset, power, pyOCD and DFU upload; 240/72 MHz; CI green; merged |
