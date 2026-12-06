# KheangMenu — local settings source

This is a C++17 library for an application you own. It stores three local settings in private library memory, validates inputs, and supports reset. It has no game integration, memory scanning, external process access, hooks, injection, or graphical interface. The settings do not change gameplay unless your own application deliberately uses them.

## Desktop build (macOS or Linux)

Requires CMake and a C++17 compiler.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

macOS normally produces `build/libKheangMenu.dylib`; Linux produces a `.so`. For an iOS app you own, add `KheangMenu.cpp` and `KheangMenu.h` to your app's Xcode target, or use a developer-owned embedded framework with normal signing. This package does not contain a compiled iOS binary or an Xcode project. No iOS build or signing has been tested.

## API

- `km_get_settings()` returns a snapshot.
- `km_set_recoil_scale`, `km_set_speed_scale`, `km_set_parachute_delay` update private demo settings and return 1 on success, 0 for invalid input.
- `km_reset_settings()` restores defaults.

A local C++ test checks defaults, valid changes, rejection of invalid values and reset. The settings are in memory only, not persisted to disk.
