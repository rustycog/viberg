# viberg

A modern C++ project.


## Build

```sh
cmake --preset linux-debug
cmake --build --preset linux-debug
ctest --preset linux-debug
```

Available presets: `{linux,macos,windows}-{debug,release,relwithdebinfo}`,
plus `*-asan` and `linux-tsan`. Requires vcpkg at `$HOME/vcpkg` (Linux/macOS)
or `%USERPROFILE%\vcpkg` (Windows).

## Layout

```
include/viberg/   public headers
src/             library + executable sources
tests/           Catch2 tests
```
