find_package(fmt        CONFIG REQUIRED)
find_package(spdlog     CONFIG REQUIRED)
find_package(SFML       CONFIG REQUIRED COMPONENTS Network Audio Graphics Window System)
find_package(imgui      CONFIG REQUIRED)
find_package(ImGui-SFML CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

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
add_executable(viberg_app main.cpp menu_scene.cpp settings_scene.cpp
  entity_manager.cpp play_scene.cpp)
target_link_libraries(viberg_app
  PRIVATE
    viberg::viberg
    spdlog::spdlog
    SFML::Network
    SFML::Audio
    SFML::Graphics
    SFML::Window
    SFML::System
    imgui::imgui
    ImGui-SFML::ImGui-SFML
    nlohmann_json::nlohmann_json
)

add_custom_command(TARGET viberg_app POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/assets $<TARGET_FILE_DIR:viberg_app>/assets
)
