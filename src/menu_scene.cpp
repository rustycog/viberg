#include "menu_scene.hpp"
#include "play_scene.hpp"
#include "settings_scene.hpp"

void MenuScene::handleEvent(const sf::Event& event) {
    if (const auto* mouse = event.getIf<sf::Event::MouseMoved>()) {
        const sf::Vector2f mpos(mouse->position);
        for (std::size_t i = 0; i < itemBounds_.size(); ++i) {
            if (itemBounds_[i].contains(mpos)) {
                selected_ = i;
                break;
            }
        }
        return;
    }

    if (const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mouse->button == sf::Mouse::Button::Left) {
            activateSelected();
        }
        return;
    }

    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (key == nullptr) { return; }

    switch (key->code) {
    case sf::Keyboard::Key::Down:
    case sf::Keyboard::Key::S:
        selected_ = (selected_ + 1) % items_.size();
        break;
    case sf::Keyboard::Key::Up:
    case sf::Keyboard::Key::W:
        selected_ = (selected_ == 0) ? items_.size() - 1 : selected_ - 1;
        break;
    case sf::Keyboard::Key::Enter:
    case sf::Keyboard::Key::Space:
        activateSelected();
        break;
    default:
        break;
    }
}

void MenuScene::activateSelected() {
    switch (selected_) {
    case 0:
        manager_.changeScene(std::make_unique<PlayScene>(manager_, font_));
        break;
    case 1:
        manager_.changeScene(std::make_unique<SettingsScene>(manager_, font_));
        break;
    case 2:
        manager_.requestQuit();
        break;
    }
}

void MenuScene::update(sf::Time /*delta*/) {}

void MenuScene::render(sf::RenderWindow& window) {
    window.clear(sf::Color(30, 30, 30));

    const auto winSize = window.getSize();
    const float cx = static_cast<float>(winSize.x) / 2.F;
    const float cy = static_cast<float>(winSize.y) / 2.F;

    sf::Text title(font_, "VIBERG", 48);
    {
        const auto b = title.getLocalBounds();
        title.setOrigin({b.position.x + b.size.x / 2.F, b.position.y + b.size.y / 2.F});
        title.setPosition({cx, cy - 210.F});
        title.setFillColor(sf::Color::White);
    }
    window.draw(title);

    const float startY = cy - 20.F;
    const float spacing = 60.F;
    itemBounds_.resize(items_.size());
    for (std::size_t i = 0; i < items_.size(); ++i) {
        sf::Text item(font_, items_[i], 32);
        {
            const auto b = item.getLocalBounds();
            item.setOrigin({b.position.x + b.size.x / 2.F, b.position.y + b.size.y / 2.F});
            item.setPosition({cx, startY + static_cast<float>(i) * spacing});
        }
        item.setFillColor(i == selected_ ? sf::Color::Yellow : sf::Color(180, 180, 180));
        itemBounds_[i] = item.getGlobalBounds();
        window.draw(item);
    }
}
