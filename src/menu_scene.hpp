#pragma once

#include "scene.hpp"

#include <SFML/Graphics.hpp>

#include <array>
#include <cstddef>
#include <string>

class MenuScene : public Scene {
public:
    using Scene::Scene;

    void handleEvent(const sf::Event& event) override;
    void update(sf::Time delta) override;
    void render(sf::RenderWindow& window) override;

private:
    static constexpr std::array<const char*, 3> items_{"Play", "Settings", "Quit"};
    std::size_t selected_{0};
};
