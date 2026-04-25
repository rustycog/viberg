#pragma once

#include "scene.hpp"

class DemoScene : public Scene {
public:
    using Scene::Scene;

    void handleEvent(const sf::Event& event) override;
    void update(sf::Time delta) override;
    void render(sf::RenderWindow& window) override;
};
