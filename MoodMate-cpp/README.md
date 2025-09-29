# MoodMate (C++)

Simple CLI mood tracker with context-aware affirmations and weekly summaries.

## Build

```bash
cmake -S . -B build
cmake --build build -j 4
```

## Run

```bash
./build/moodmate help
./build/moodmate log happy "Had coffee with a friend"
./build/moodmate log tired "long study session" --tags study,late
./build/moodmate affirm anxious "deadline tomorrow"
./build/moodmate moods
./build/moodmate week
./build/moodmate week --tag study
```

Data stores in `~/.moodmate/mood_log.csv`.

## Tests

This minimal project compiles without an external test framework. Manual smoke tests:

- Log entries:
  - `./build/moodmate log sad "missed the bus"`
  - Verify `~/.moodmate/mood_log.csv` appended
- Affirmation generation:
  - `./build/moodmate affirm anxious "exam soon"`
- Weekly summary:
  - `./build/moodmate week`

Extras
- `./build/moodmate moods` lists supported mood keywords
- Typos get suggestions: `./build/moodmate affirm angryy` -> suggests `angry`

Add your preferred test framework (e.g., Catch2, GoogleTest) if needed.
