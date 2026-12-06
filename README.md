# KheangTraining

A standalone C++17 training progress library. It records practice sessions,
validates inputs, tracks progress statistics, and supports reset. It has no
game integration, no memory scanning, no external process access, no hooks,
and no injection support.

## API

- `kt_get_progress()` returns a snapshot: sessions completed, best score,
  average score, total minutes, daily goal.
- `kt_record_session(score, duration_minutes)` records a session and
  returns 1 on success, 0 for invalid input (score must be 0-100,
  duration 1-1440 minutes).
- `kt_set_daily_goal(minutes)` sets the daily goal (1-600 minutes).
- `kt_reset_progress()` restores the defaults (no sessions, 30 minute goal).

Progress is kept in memory only, not persisted to disk.

## Build (macOS or Linux host)

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## iOS build

GitHub Actions builds `KheangTraining.dylib` for iOS arm64 on a macOS
runner (see `.github/workflows/build.yml`) and uploads it as the
`KheangTraining-dylib` artifact after verifying the Mach-O format and
architecture.
