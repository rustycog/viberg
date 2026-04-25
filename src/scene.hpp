#pragma once

#include <SFML/Graphics.hpp>
#include <memory>

class SceneManager;

class Scene {
public:
    Scene(SceneManager& manager, sf::Font& font) : manager_{manager}, font_{font} {}
    virtual ~Scene() = default;

    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
    Scene(Scene&&) = delete;
    Scene& operator=(Scene&&) = delete;

    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(sf::Time delta) = 0;
    virtual void render(sf::RenderWindow& window) = 0;

protected:
    SceneManager& manager_;
    sf::Font& font_;
};

class SceneManager {
public:
    SceneManager() = default;

    void changeScene(std::unique_ptr<Scene> scene) { next_ = std::move(scene); }
    void requestQuit() { quit_ = true; }
    [[nodiscard]] bool quitRequested() const { return quit_; }

    void handleEvent(const sf::Event& event) {
        applyPendingTransition();
        if (current_ != nullptr) { current_->handleEvent(event); }
    }

    void update(sf::Time delta) {
        applyPendingTransition();
        if (current_ != nullptr) { current_->update(delta); }
    }

    void render(sf::RenderWindow& window) {
        applyPendingTransition();
        if (current_ != nullptr) { current_->render(window); }
    }

private:
    void applyPendingTransition() {
        if (next_ != nullptr) {
            current_ = std::move(next_);
        }
    }

    std::unique_ptr<Scene> current_;
    std::unique_ptr<Scene> next_;
    bool quit_ = false;
};
