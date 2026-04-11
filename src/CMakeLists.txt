find_package(fmt     CONFIG REQUIRED)
find_package(spdlog  CONFIG REQUIRED)

# ── Library ───────────────────────────────────────────────────────────────────
add_library(viberg viberg.cpp)
add_library(viberg::viberg ALIAS viberg)

target_include_directories(viberg
  PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(viberg PUBLIC cxx_std_20)
target_link_libraries(viberg
  PUBLIC  project_warnings
  PRIVATE fmt::fmt
)

# ── Executable ────────────────────────────────────────────────────────────────
add_executable(viberg_app main.cpp)
target_link_libraries(viberg_app
  PRIVATE
    viberg::viberg
    spdlog::spdlog
)
