# T011 DEV_NOTES

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T010 |
| Model | sonnet, default effort |
| Branch | t011-dev-notes |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
Two small follow-ups from T010: tell developers that the dev link hides the Boards Manager release,
and make CI immune to the raw.githubusercontent.com cache and to tag pushes.

## Background
- T010 found that arduino-cli 1.6 (and so the IDE) hides an indexed platform while the sketchbook
  holds a platform with the same `packager:arch` (`hardware/KenjutsuGH/at32`): `core search` and
  `core install KenjutsuGH:at32` say "not found".
- `.github/workflows/build.yml` runs `on: push` (so also on tags) and reads the index from
  `raw.githubusercontent.com/.../main/package_at32_index.json`, which is cached for 5 minutes
  (`max-age=300`). After T010's push, main's first run and the tag's run failed on the stale index.

## Read first
- `README.md` "Development install (macOS)" (line ~309)
- `.github/workflows/build.yml`

## Do
1. README "Development install (macOS)": add a short note that while the link exists, the IDE and
   arduino-cli show the dev core and hide the Boards Manager release of KenjutsuGH:at32; to test or
   install the release, remove the link (the existing remove commands) and use Tools > Reload Board
   Data; put the link back the same way afterwards.
2. Workflow triggers: run on pushes to branches only (no tag pushes) and on pull requests.
   Use GitHub's documented syntax (`branches: ['**']` without a `tags` filter, or `tags-ignore`);
   check the docs, do not guess.
3. Workflow index: read the index from the checkout itself
   (`file://$GITHUB_WORKSPACE/package_at32_index.json`) instead of the raw URL, so a commit is always
   tested with its own index. The platform zip and toolchain still download from GitHub and xPack.
   Keep a comment saying why.
4. Validate the YAML (`yaml.safe_load`; `actionlint` only if already installed).

## Tests and checks
- After Pieter's yes to the push: the branch run is green, and pushing main gives a green run
  (`gh run list --workflow build.yml`). No tag is created in this task, so no tag run should appear.

## Do not
- No code, board, index or version changes. No release.

## Done when
- README note in place; CI runs on branches and pull requests only and uses the checkout's index;
  runs on the branch and main are green.
