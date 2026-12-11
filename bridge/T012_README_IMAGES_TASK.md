# T012 README_IMAGES

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T010, T011 |
| Model | sonnet, default effort |
| Branch | t012-readme-images |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
Replace the README's outdated IDE 1 screenshots with Arduino IDE 2.3 screenshots of the v0.2.0
KenjutsuGH package, add a CPU speed screenshot, and move CI off `actions/checkout@v4`.

## Background
- Pieter took new screenshots from a fresh Boards Manager install of KenjutsuGH:at32 0.2.0.
  Chat cropped them to the menus only. Cleaned files (use these, not the originals):
  `/Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/screenshots/clean/`
  `BoardsManagerAT32.png`, `BoardSelected.png`, `UploadMethods.png`, `CpuSpeed.png`.
- Still current and kept as they are: `images/DFU.png`, `images/OpenOCD.png`, `images/OpenOCD_STLink.png`.
- T011's report: `actions/checkout@v4` shows a Node.js 20 deprecation annotation in CI.

## Read first
- README "Adding the Core to Arduino", "Uploading to the WeActStudio board", "CPU speed menu"
- `.github/workflows/build.yml`

## Do
1. Copy the four cleaned PNGs into `images/`, replacing the three old files of the same name and
   adding `CpuSpeed.png`. Do not change the originals in `screenshots/`.
2. README: remove "(The screenshots below show the older package and board names.)". Fix the alt
   texts (UploadMethods is "Upload methods", OpenOCD_STLink is "Artery OpenOCD ST-Link"). Rename the
   heading "Uploading to the WeActStudio board" to "Uploading a sketch". Add `CpuSpeed.png` at the top
   of "CPU speed menu" with alt "CPU speed menu". Use the same `width="70%"` style as the others, or
   a smaller width if a cropped image would show larger than its real size; say which.
3. Workflow: move `actions/checkout` to the current major version, checked on
   github.com/actions/checkout (releases), not guessed. Leave other actions unless they show the
   same deprecation.

## Tests and checks
- Every `images/` file the README names exists, and no file in `images/` is unused
  (except those still named).
- YAML validates. After Pieter's yes to the push: CI green on branch and main, no Node 20 annotation.
- Look at the README on GitHub after the push (or a local Markdown preview) and say whether the
  images render.

## Do not
- No code, board, index or version changes. No release.

## Done when
- README shows the four current screenshots; CI green on the new checkout version.
