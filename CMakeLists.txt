cmake_minimum_required(VERSION 3.25)

project(
  myproject
  VERSION 0.1.0
  DESCRIPTION "A modern C++ project"
  LANGUAGES CXX
)

# ── Standards & compiler settings ────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Emit compile_commands.json for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ── Options ───────────────────────────────────────────────────────────────────
option(BUILD_TESTS       "Build test suite"       ON)
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

# ── Warnings ──────────────────────────────────────────────────────────────────
add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE
  $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:
    -Wall -Wextra -Wpedantic -Wshadow -Wnon-virtual-dtor
    -Wold-style-cast -Wcast-align -Wunused -Woverloaded-virtual
    -Wconversion -Wsign-conversion -Wnull-dereference
    -Wdouble-promotion -Wformat=2>
  $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
)

# ── Subdirectories ────────────────────────────────────────────────────────────
add_subdirectory(src)

if(BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
