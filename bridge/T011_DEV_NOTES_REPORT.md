# T011 DEV_NOTES: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t011-dev-notes |
| Commits | see `git log --oneline --grep T011` |
| Pushed / merged | pushed and merged to main (header said ask; Pieter said yes to both) |
| Build | CI compile job: 6 sketches, 0 warnings outside the sketches, on branch and main |
| Tests | CI runs: branch 48749620983 success, main 48749795395 success; no tag run |
| Model used | sonnet (Sonnet 5.5), default effort |
| Installs | none |

## What was done
- README "Development install (macOS)": a note after the remove commands that the dev link hides
  the Boards Manager release of KenjutsuGH:at32 (same `packager:arch`), with the remove, Reload
  Board Data and put-back steps.
- `.github/workflows/build.yml`: `on: push: branches: ['**']` plus `pull_request`. GitHub docs:
  with only a branches filter, "the workflow won't run for events affecting the undefined Git ref",
  so tag pushes give no run. Comment in the file says so.
- The index now comes from `file://$GITHUB_WORKSPACE/package_at32_index.json`, set in the install
  step, with a comment on the 5-minute raw URL cache. The platform zip and toolchain still
  download from GitHub releases and xPack (CI log: `KenjutsuGH:at32@0.2.0 downloaded`).

## Deviations from the task
None. Extra check: arduino-cli 1.6 locally, with a throwaway data folder in the scratchpad,
read the `file://` index and listed KenjutsuGH:at32 0.2.0. YAML checked with `yaml.safe_load`;
`actionlint` is not installed, so not run.

## Failed commands
None. (A first `gh run list --branch main --limit 1` lookup right after the push returned the
previous T010 run because the new run was not registered yet; re-read the list and watched the
right run ID.)

## Questions for Chat
None.

## For Pieter to check by hand
- Nothing required. The README note can be read on GitHub if wanted.

## Suggested next task
`actions/checkout@v4` gives a Node.js 20 deprecation annotation; move to the current major.
