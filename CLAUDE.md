# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Commands

### Configure & Build

```bash
cmake --preset linux-debug          # Configure (also: linux-release, linux-asan, linux-tsan, linux-relwithdebinfo)
cmake --build --preset linux-debug  # Build
```

Build outputs go to `build/{preset}/`. Assets (`assets/`) are copied to the build output directory post-build.

### Run Tests

```bash
ctest --preset linux-debug                              # Run all tests
ctest --preset linux-debug --verbose                    # Verbose output
./build/linux-debug/tests "greet returns formatted string"  # Run single test by name
./build/linux-debug/tests --tags "[viberg]"             # Run tests by tag
```

### Lint / Format

```bash
clang-format -i <file>  # Auto-format a file
```

Clang-tidy runs automatically via clangd (see `.clangd`). The compilation database is generated at `build/linux-debug/compile_commands.json`.

## Architecture

This is a C++20 arena shooter game built with SFML and ImGui, using CMake presets and vcpkg for dependency management.

**Structure:**
- `include/viberg/` — Public API headers for the `viberg` library (installed/exported)
- `src/` — Library implementation, scene system, ECS, and the `viberg_app` executable
- `tests/` — Catch2 test suite
- `assets/` — Fonts, textures, and other runtime assets (copied to build dir post-build)

**Library (`viberg`):** Static library exposing a small public API via `include/viberg/`. Uses `fmt` for string formatting.

**Scenes:** A virtual `Scene` base class defines the interface (handleEvent, update, render). The `SceneManager` owns the current scene and supports deferred transitions via `changeScene()`. Concrete scenes:
- [`MenuScene`](src/menu_scene.hpp) — Main menu with Play, Settings, Quit options
- [`PlayScene`](src/play_scene.hpp) — The arena shooter gameplay
- [`SettingsScene`](src/settings_scene.hpp) — Settings screen (stub)

**ECS (Entity Component System):** Used by `PlayScene` for game objects.
- [`Entity`](src/entity.hpp) — Game object with optional component pointers (transform, collision, input, score, shape, lifespan). Managed via `std::shared_ptr`.
- [`EntityManager`](src/entity_manager.hpp) — Owns all entities, supports lookup by tag, and runs per-frame updates.
- Components ([`components.hpp`](src/components.hpp)) follow a simple struct-based design: `cTransform`, `cShape`, `cCollision`, `cScore`, `cLifeSpan`, `cInput`.

**Config:** `PlayScene` loads gameplay parameters from a JSON config file via `nlohmann_json`. Player, enemy, and bullet properties are configurable.

**RNG:** [`xoshiro.hpp`](src/xoshiro.hpp) provides Xoshiro256++ (public domain by Blackman & Vigna), wrapped as a C++ random engine.

**Executable (`viberg_app`):** Main loop in [`main.cpp`](src/main.cpp) sets up SFML window, ImGui-SFML, font loading, and delegates to `SceneManager` each frame. The view is resized on window resize to maintain coordinate consistency.

**Tests:** Catch2 v3 with `catch_discover_tests()` for automatic CTest registration. Currently tests the `viberg::greet()` function.

**Dependencies** (managed via vcpkg at `$HOME/vcpkg`): `catch2`, `fmt`, `spdlog` (with fmt feature), `sfml`, `imgui`, `imgui-sfml`, `nlohmann-json`.

**Build presets** output to `build/{preset}/`. Available presets: `linux-debug`, `linux-release`, `linux-relwithdebinfo`, `linux-asan` (AddressSanitizer + UBSan), `linux-tsan` (ThreadSanitizer), plus macOS and Windows variants. Strict warnings enabled (Wall, Wextra, Wpedantic, Wshadow, Wconversion, etc.).

## Code Style

`.clang-format` uses LLVM style with C++20, 100-column limit, 4-space indentation. Include ordering: project headers → third-party → standard library.

Clang-tidy checks enabled: `modernize`, `readability`, `performance`, `bugprone`, `cppcoreguidelines` (with some exclusions — see `.clangd`). Clangd has inlay hints enabled for parameter names and deduced types.
