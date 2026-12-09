# T005 RELEASE_010

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T001-T004 |
| Model | sonnet, high effort |
| Branch | t005-release-010 |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | ask (GitHub release and tag are public: show Pieter the notes and asset first) |

## Goal
Boards Manager users of `https://raw.githubusercontent.com/KenjutsuGH/ArduinoCore-AT32F4/main/package_at32_index.json`
can install v0.1.0 with everything from T001-T004, on Apple Silicon too. v0.0.9 stays installable.

## Do
1. Read the current Arduino package index specification (arduino-cli docs) before editing the index.
2. `platform.txt` version 0.1.0. README: "What's new in 0.1.0" (CPU speed menu, timing fixes, SPI
   rounding, pyOCD and dfu-util upload, USB CDC Serial, port recognition) and that the pyOCD method
   needs `AT32_STM32duino/install.sh` (or `pyocd` plus the patched pack; say exactly what).
3. Release archive: built from the tag with `git archive`, one top-level folder, without `bridge/`,
   `images/` and other non-core files (`.gitattributes` `export-ignore`). Record its SHA-256 and size.
   Host it as a GitHub release asset (not the auto-generated tag zip, whose checksum is not guaranteed
   stable). Check `gh` works first; if not, stop and ask.
4. `package_at32_index.json`: add a 0.1.0 platform entry (url, archiveFileName, checksum, size,
   boards list, toolsDependencies) and keep 0.0.9. Fix the toolchain hosts: the darwin-arm64 gcc is
   listed under `x86_64-apple-darwin`; add a proper `arm64-apple-darwin` entry (and keep an x86_64 one
   pointing at the x86_64 build). Decide, with evidence, whether 0.1.0 should depend on gcc 11.2.1
   (as now) or 13.2.1 (what T001-T004 were tested with); whichever you choose, step 5 tests it.
   Validate the JSON.
5. Install test as a user would: move the dev symlink `~/Documents/Arduino/hardware/WeActStudio/at32f403a`
   aside (put it back at the end), serve the new index from a `file://` URL with arduino-cli
   (`--additional-urls`), install 0.1.0, compile Blink and ClockCheck at 240 and 72 MHz, upload Blink
   with pyOCD if the ST-Link is wired. Then remove the test install and restore the symlink.
6. Only after Pieter says yes: push the branch, merge to main, create tag `v0.1.0` and the GitHub
   release with the asset and notes. Then check the raw index URL serves the new file and that
   arduino-cli can install 0.1.0 from it.

## Do not
- Do not delete or rewrite the v0.0.9 entry or tag. No F405 work.

## Done when
- v0.1.0 installs from the public index on this Mac and compiles; the report gives the release URL.
