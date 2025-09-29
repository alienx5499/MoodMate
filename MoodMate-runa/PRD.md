# MoodMate (Runa) – Minimal PRD

Purpose: Implement the same CLI behavior as the C++ version to validate Runa’s real-world usability. Keep scope tight and parity-focused.

## Scope (Parity with C++)
- CLI commands
  - `help`
  - `moods` (list supported moods)
  - `log <mood> [note...] [--tags t1,t2]`
  - `affirm <mood> [note...]`
  - `week [--tag t]` (shows last 7 days, optionally filtered by tag)
- Features
  - Context-aware affirmations (≥10 moods)
  - Mood normalization (e.g., joy → happy)
  - Typo suggestion (edit distance ≤ 2)
  - Tags on entries (`--tags a,b`)
  - Frequency‑sorted weekly summary with ASCII bars
- Persistence
  - Append‑only CSV at `~/.moodmate/mood_log.csv`
    - Columns: `timestampISO,mood,"note",tags`

## Non‑Goals
- Networking, GUI, remote sync, or DB
- Config files beyond CSV log

## Acceptance Criteria
- Running `moods` prints the supported mood list
- `log happy "note" --tags a,b` appends a new row to the CSV
- `affirm anxious "deadline"` returns a relevant message
- `week` shows totals sorted by frequency; `week --tag a` filters
- Unknown mood in `affirm` yields default affirmation with "Did you mean 'X'?" if close

## Technical Constraints (Runa)
- Provide type‑safe domain types (Entry, Summary)
- Pure functions for: normalization, suggestion, summarization
- Side‑effects isolated for: file I/O and CLI parsing

## Deliverables
- `src/` with modules:
  - `entry` (model + helpers)
  - `storage` (CSV read/write)
  - `affirmations` (rules + normalize + suggest)
  - `summary` (aggregate + render)
  - `main` (CLI router)
- Build/run instructions in `README.md`

## Smoke Tests
- `log happy "coffee"` → file grows; `week` shows `happy: 1`
- `affirm angryy` → default with suggestion `angry`
- `log tired "study" --tags study,late`; `week --tag study` → only that entry
