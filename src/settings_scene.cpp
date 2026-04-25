#include "settings_scene.hpp"
#include "menu_scene.hpp"

void SettingsScene::handleEvent(const sf::Event& event) {
    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (key == nullptr) { return; }

    if (key->code == sf::Keyboard::Key::Escape) {
        manager_.changeScene(std::make_unique<MenuScene>(manager_, font_));
    }
}

void SettingsScene::update(sf::Time /*delta*/) {}

void SettingsScene::render(sf::RenderWindow& window) {
    window.clear(sf::Color(30, 30, 30));

    const auto winSize = window.getSize();
    const float cx = static_cast<float>(winSize.x) / 2.F;
    const float cy = static_cast<float>(winSize.y) / 2.F;

    sf::Text title(font_, "Settings", 36);
    {
        const auto b = title.getLocalBounds();
        title.setOrigin({b.position.x + b.size.x / 2.F, b.position.y + b.size.y / 2.F});
        title.setPosition({cx, cy - 40.F});
        title.setFillColor(sf::Color::White);
    }
    window.draw(title);

    sf::Text hint(font_, "Press Escape to return", 18);
    {
        const auto b = hint.getLocalBounds();
        hint.setOrigin({b.position.x + b.size.x / 2.F, b.position.y + b.size.y / 2.F});
        hint.setPosition({cx, cy + 40.F});
        hint.setFillColor(sf::Color(120, 120, 120));
    }
    window.draw(hint);
}
