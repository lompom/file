# Agent guide

For any coding agent. Goal: find and change code using as few tokens as possible.

## Rules

1. Never read `main.m` whole (about 13,000 lines). Nor `README.md`, `RELEASE_NOTES_*`, `*.lproj/*`.
2. Search first, then read only the matching range (40-120 lines).
3. Search `*.m *.h` only; translations and release notes drown results.
4. Do not re-read a file you just edited.
5. Keep command output short: `-l`, `-c`, `| head`, `| tail`.

## Commands

```sh
# Map main.m: sections and classes with line numbers
grep -nE '^#pragma mark|^@(interface|implementation) ' main.m
# Where is a symbol?
grep -n 'SYMBOL' *.m *.h | head -30
# Which files mention it?
grep -l 'SYMBOL' *.m *.h
# Methods of one class (START = its @implementation line)
awk 'NR>=START && /^[-+] ?\(/{print NR": "$0} NR>START && /^@end/{exit}' main.m
# Read a range
sed -n '100,180p' main.m
# One translation key (never open the tables)
grep -n '^"KEY" = ' en.lproj/Localizable.strings
```

## Layout

| Path | Holds |
|---|---|
| `main.m` | Screens, tabs, windows, app start |
| `WQUI.[hm]` | Shared UI helpers |
| `WQWindows.[hm]` | Saved windows and tab stacks (no UIKit) |
| `WQTheme.[hm]` | Colors and themes |
| `WQAccess*`, `WQCore*`, `WQHotdog*` | File access. Leave alone for UI work |
| `*.lproj/` | 44 languages |
| `tests/` | Tests; `build.sh` runs them first |

## Gotchas

- Tab indexes are saved on users' devices: 0 Browse, 1 My Repos, 2 Clean, 3 window switcher, 4 Recents. Add at the end, never reorder without migrating.
- iPhone shows only tabs 0 and 4 (`barNavs:`); tools are pushed on Browse. Never use `selectedIndex` as a saved tab number.
- A new UI string needs a key in all 44 `.lproj/Localizable.strings`. `sr` uses Latin script.
- Some tests match exact source text (`tests/browser_ui_regressions.py`).
- Linux cannot build the app. Run `python3 tests/test_localization.py` and `python3 tests/browser_ui_regressions.py`; the full build runs on Codemagic (`codemagic.yaml`) or `.github/workflows/build.yml`.

## Current work: Apple Files style layout

One milestone at a time, keep every function, UI only.

- [x] 1. Browse and Recents tabs, iPad sidebar
- [x] 1b. iPhone: only Browse and Recents in the tab bar; tools move into a Tools section
- [x] 2. One "..." menu with Select; list/grid, sort, selection toolbar and search already existed
- [x] 3a. Browse order: Locations, Favorites, Tools
- [ ] 3b. iPad sidebar groups (needs the iOS 18 `UITab` API)
- [x] 4. Rows (date, size, kind), grouped long-press menu; Get Info unchanged
- [x] 5. Recents search; plain lists for Recents and Favorites
