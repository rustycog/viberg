# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Commands

### Configure & Build

```bash
cmake --preset linux-debug          # Configure (also: linux-release, linux-asan, linux-tsan)
cmake --build --preset linux-debug  # Build
```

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

This is a modern C++20 library project using CMake presets and vcpkg for dependency management.

**Structure:**
- `include/viberg/` — Public API headers (installed/exported)
- `src/` — Library implementation (`viberg`) and demo executable (`viberg_app`)
- `tests/` — Catch2 test suite

**Library (`viberg`):** Static library exposing functions via `include/viberg/`. Uses `fmt` for string formatting. Built with strict warnings (Wall, Wextra, Wpedantic) and C++20 extensions disabled.

**Executable (`viberg_app`):** Demonstrates library usage; links against `viberg::viberg` and `spdlog` for logging.

**Tests:** Catch2 v3 with `catch_discover_tests()` for automatic CTest registration.

**Dependencies** (managed via vcpkg at `$HOME/vcpkg`): `catch2`, `fmt`, `spdlog` (with fmt feature).

**Build presets** output to `build/{preset}/`. Sanitizer presets: `linux-asan` (AddressSanitizer + UBSan), `linux-tsan` (ThreadSanitizer).

## Code Style

`.clang-format` uses LLVM style with C++20, 100-column limit, 4-space indentation, and include ordering: project headers → standard library → third-party.

Clang-tidy checks enabled: `modernize`, `readability`, `performance`, `bugprone`, `cppcoreguidelines` (with some exclusions — see `.clangd`).
