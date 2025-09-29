# MoodMate Monorepo

Subprojects:
- `MoodMate-cpp`: C++ CLI app (reference implementation)
- `MoodMate-runa`: Runa PRD and future implementation
- `MoodMate-ts`: TypeScript PRD and future implementation

## Quick Start (C++)

Build and run the CLI:

```bash
cmake -S MoodMate-cpp -B MoodMate-cpp/build
cmake --build MoodMate-cpp/build -j 4
./MoodMate-cpp/build/moodmate help
```

Data location:
- Default (repo-local): `MoodMate-cpp/data/mood_log.csv`
- Override per-run: `./MoodMate-cpp/build/moodmate --data-dir ./custom_data log happy "note"`
- Or via env: `export MOODMATE_DATA_DIR=./custom_data`

Examples:
```bash
./MoodMate-cpp/build/moodmate log happy "Had coffee" --tags social,morning
./MoodMate-cpp/build/moodmate affirm anxious "deadline tomorrow"
./MoodMate-cpp/build/moodmate moods
./MoodMate-cpp/build/moodmate week
./MoodMate-cpp/build/moodmate week --tag social
```

## Project Docs
- Runa PRD: `MoodMate-runa/PRD.md`
- TypeScript PRD: `MoodMate-ts/PRD.md`

## Repository Hygiene
- `.gitignore` ignores build outputs and `MoodMate-cpp/data/*` (keeps `.gitkeep`).
- Do not commit personal data; CSV is ignored by default.
