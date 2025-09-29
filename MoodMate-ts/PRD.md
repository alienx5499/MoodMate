# MoodMate (TypeScript) – CLI Parity PRD

Purpose: Provide a Node.js/TypeScript CLI with feature parity to the C++ version for easier distribution and rapid iteration.

## Scope
- CLI commands
  - `help`, `moods`, `log <mood> [note...] [--tags t1,t2]`, `affirm <mood> [note...]`, `week [--tag t]`
- Features
  - Context‑aware affirmations (≥10 moods)
  - Mood normalization and typo suggestions
  - Tags in entries; frequency‑sorted weekly summary
- Persistence
  - CSV at `~/.moodmate/mood_log.csv`

## Acceptance Criteria
- Same behavior/output semantics as the C++ implementation
- Packaged as `npm` script (`npm run build && node dist/main.js ...`)

## Deliverables
- `src/` modules: `entry`, `storage`, `affirmations`, `summary`, `main`
- `package.json`, `tsconfig.json`, build/run docs in `README.md`

## Smoke Tests
- Log, affirm, moods, week, week --tag behave as in C++ version
