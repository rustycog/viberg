#include "menu_scene.hpp"

#include "viberg/viberg.hpp"

#include <SFML/Graphics.hpp>
#include <imgui-SFML.h>
#include <imgui.h>
#include <spdlog/spdlog.h>

#include <filesystem>

int main() {
    spdlog::info("{}", viberg::greet("world"));

    const std::filesystem::path exeDir = std::filesystem::canonical("/proc/self/exe").parent_path();
    const std::string fontPath = (exeDir / "assets/fonts/Monocraft.ttc").string();

    sf::RenderWindow window(sf::VideoMode({1280, 720}), "viberg");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window)) {
        spdlog::error("Failed to initialise ImGui-SFML");
        return 1;
    }

    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();
    io.Fonts->AddFontFromFileTTF(fontPath.c_str(), 16.F);

    sf::Font font;
    if (!font.openFromFile(fontPath)) {
        spdlog::error("Failed to load font: {}", fontPath);
        return 1;
    }

    SceneManager sceneManager;
    sceneManager.changeScene(std::make_unique<MenuScene>(sceneManager, font));

    sf::Clock clock;
    while (window.isOpen() && !sceneManager.quitRequested()) {
        while (const std::optional event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>()) {
                window.close();
                break;
            }
            sceneManager.handleEvent(*event);
        }

        sf::Time delta = clock.restart();
        ImGui::SFML::Update(window, delta);
        sceneManager.update(delta);

        sf::Vector2u winSize = window.getSize();
        sf::View view(sf::FloatRect({0.F, 0.F},
                                    {static_cast<float>(winSize.x), static_cast<float>(winSize.y)}));
        window.setView(view);

        sceneManager.render(window);

        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}
