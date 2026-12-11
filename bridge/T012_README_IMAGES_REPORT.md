# T012 README_IMAGES: report

| Field | Value |
| --- | --- |
| Result | DONE (pending push and CI; see "Pushed / merged") |
| Branch | t012-readme-images |
| Commits | see `git log --oneline --grep T012` |
| Pushed / merged | not yet (header says ask for both) |
| Build | no code change; workflow YAML parses (python3 yaml.safe_load) |
| Tests | README image check: 7 of 7 named files exist, 0 unused files in `images/` |
| Model used | sonnet (Sonnet 5.5), default effort |
| Installs | none |

## What was done
- Copied the four cleaned PNGs from `screenshots/clean/` into `images/` (3 replaced, `CpuSpeed.png` added). Originals untouched.
- README: dropped the "(The screenshots below show the older package and board names.)" note; heading now "Uploading a sketch"; alt texts fixed ("Upload methods", "Artery OpenOCD ST-Link"); `CpuSpeed.png` added at the top of "CPU speed menu".
- Workflow: `actions/checkout@v4` -> `@v7`. Checked on GitHub: latest release v7.0.1 (2026-07-20), the `v7` tag exists, and its `action.yml` runs on `node24`.

## Deviations from the task
- Image width: the four new images use a pixel width equal to their real size (400, 602, 628, 494) instead of `width="70%"`. They are 72 dpi crops, and 70% of GitHub's ~880 px README column (~616 px) would scale three of the four up. The `height="70%"` was dropped from these four, because it has no effect. DFU, OpenOCD and OpenOCD_STLink keep `width="70%" height="70%"`.
- `arduino/setup-arduino-cli@v2` left as it is: its `action.yml` already runs on `node24`.
- No links pointed to the old heading anchor, so nothing else needed changing.

## Failed commands
None

## Questions for Chat
None

## For Pieter to check by hand
- The README on GitHub after the push: do the images render at a good size?

## Suggested next task
None
