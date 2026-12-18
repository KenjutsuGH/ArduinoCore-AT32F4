# T018 RELEASE_030

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T014, T015, T016, T017 |
| Model | sonnet, high effort |
| Branch | t018-release-030 |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | ask: v0.3.0 as described below |

## Goal
Release v0.3.0 of KenjutsuGH:at32 with hardware Wire and Wire2 (T015), the SPI and library
compatibility work (T016) and the SPI transaction fix (T017).

## Background
- T014 is the model: git archive asset, SHA-256 and size, file:// install test with the dev link
  aside, index entry pushed only after the release asset exists (CI reads the index from the
  checkout), tag and GitHub release only after Pieter's yes, then live checks.
- A minor version, because behaviour changes for users: `Wire` is now hardware I2C on the F403A
  (`SoftWire` keeps the old bit-bang), `LSBFIRST`/`MSBFIRST` are an enum (`#ifdef MSBFIRST` is now
  false), `Arduino.h` includes `<math.h>` (globals named `y0`, `y1`, `j0`, `yn` clash), and
  `-fdata-sections` changes every image. These go in the release notes under "Changes that can
  affect sketches".
- The F405 is still a preview (board not delivered). On it `Wire` is still the software one.

## Read first
- `bridge/T014_RELEASE_021_TASK.md` and its report; T015 to T017 reports
- README "What's new" sections, `platform.txt`, `package_at32_index.json` (KenjutsuGH package)

## Do
1. `platform.txt` 0.3.0. README "What's new in 0.3.0" with the features and the "Changes that can
   affect sketches" list above; the F405 preview note says 0.3.0.
2. Archive, checksum, index entry (same boards and tool dependencies as 0.2.1; keep older entries;
   WeActStudio untouched), JSON valid.
3. Install test as in T014 from a file:// index: install 0.3.0 and also `core upgrade` from 0.2.1;
   compile the 8 CI builds plus Adafruit SSD1306 `ssd1306_128x64_i2c` and U8g2 HelloWorld (HW I2C).
   `.bin` of the 8 CI builds from the installed 0.3.0 must be byte-identical to dev builds from main.
4. Hardware from the installed package (OLED on PB6/PB7, ST-Link attached): pyOCD upload of
   ClockCheck at 240 MHz (USB CDC enumerates, clock numbers as before), then I2CScanner finds 0x3C,
   then U8g2 HelloWorld shows on the OLED (ask Pieter to confirm what he sees). If anything is not
   attached, say so.
5. Only after Pieter says yes: push, merge, tag `v0.3.0`, GitHub release with asset and notes (the
   notes include the "Changes that can affect sketches" list), index commit after the asset exists,
   live checks (raw index, `core search`, live install) and CI on main green.
6. Update `.github` nothing; no other code changes.

## Do not
- No code changes beyond version and docs. No change to older tags, assets or the WeActStudio package.
- No F405 hardware claims.

## Done when
- v0.3.0 is live, installs and upgrades from Boards Manager, runs on the BlackPill with the OLED;
  CI on main green.
