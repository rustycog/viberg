find_package(fmt     CONFIG REQUIRED)
find_package(spdlog  CONFIG REQUIRED)

# ── Library ───────────────────────────────────────────────────────────────────
add_library(mylib mylib.cpp)
add_library(myproject::mylib ALIAS mylib)

target_include_directories(mylib
  PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(mylib PUBLIC cxx_std_20)
target_link_libraries(mylib
  PUBLIC  project_warnings
  PRIVATE fmt::fmt
)

# ── Executable ────────────────────────────────────────────────────────────────
add_executable(myapp main.cpp)
target_link_libraries(myapp
  PRIVATE
    myproject::mylib
    spdlog::spdlog
)
