#include "play_scene.hpp"
#include "menu_scene.hpp"

#include <imgui.h>
#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

#include <cmath>
#include <filesystem>
#include <fstream>

#include <SFML/Graphics.hpp>

PlayScene::PlayScene(SceneManager& manager, sf::Font& font)
    : Scene(manager, font), scoreText_(font) {
    const std::filesystem::path exeDir =
        std::filesystem::canonical("/proc/self/exe").parent_path();
    loadConfig((exeDir / "assets/config.json").string());

    scoreText_.setCharacterSize(24);
    scoreText_.setFillColor(sf::Color::White);
    scoreText_.setPosition({0, 0});

    rng_.seed(rd_());
    spdlog::info("PlayScene initialized");
}

void PlayScene::loadConfig(const std::string& path) {
    std::ifstream inFile(path);
    if (!inFile.is_open()) {
        spdlog::warn("Cannot open config file: {}, using defaults", path);
        return;
    }

    nlohmann::json j;
    inFile >> j;

    if (j.contains("window")) {
        const auto& w = j["window"];
        windowSize_ = {w.value("width", 1280U), w.value("height", 720U)};
        framerate_ = w.value("framerate", 60);
        // fullscreen is ignored — window is owned by main.cpp
    }

    if (j.contains("player")) {
        const auto& p = j["player"];
        playerCfg_.shapeRadius = p.value("shapeRadius", 32);
        playerCfg_.collisionRadius = p.value("collisionRadius", 32);
        playerCfg_.speed = p.value("speed", 5.F);
        if (p.contains("fillColor")) {
            const auto& c = p["fillColor"];
            playerCfg_.fillR = c.at(0).get<int>();
            playerCfg_.fillG = c.at(1).get<int>();
            playerCfg_.fillB = c.at(2).get<int>();
        }
        if (p.contains("outlineColor")) {
            const auto& c = p["outlineColor"];
            playerCfg_.outlineR = c.at(0).get<int>();
            playerCfg_.outlineG = c.at(1).get<int>();
            playerCfg_.outlineB = c.at(2).get<int>();
        }
        playerCfg_.outlineThickness = p.value("outlineThickness", 4);
        playerCfg_.vertices = p.value("vertices", 8);
    }

    if (j.contains("enemy")) {
        const auto& e = j["enemy"];
        enemyCfg_.shapeRadius = e.value("shapeRadius", 32);
        enemyCfg_.collisionRadius = e.value("collisionRadius", 32);
        enemyCfg_.speedMin = e.value("speedMin", 2.F);
        enemyCfg_.speedMax = e.value("speedMax", 9.F);
        if (e.contains("outlineColor")) {
            const auto& c = e["outlineColor"];
            enemyCfg_.outlineR = c.at(0).get<int>();
            enemyCfg_.outlineG = c.at(1).get<int>();
            enemyCfg_.outlineB = c.at(2).get<int>();
        }
        enemyCfg_.outlineThickness = e.value("outlineThickness", 2);
        enemyCfg_.verticesMin = e.value("verticesMin", 3);
        enemyCfg_.verticesMax = e.value("verticesMax", 8);
        enemyCfg_.lifespan = e.value("lifespan", 90);
        enemyCfg_.spawnInterval = e.value("spawnInterval", 90);
    }

    if (j.contains("bullet")) {
        const auto& b = j["bullet"];
        bulletCfg_.shapeRadius = b.value("shapeRadius", 10);
        bulletCfg_.collisionRadius = b.value("collisionRadius", 10);
        bulletCfg_.speed = b.value("speed", 20.F);
        if (b.contains("fillColor")) {
            const auto& c = b["fillColor"];
            bulletCfg_.fillR = c.at(0).get<int>();
            bulletCfg_.fillG = c.at(1).get<int>();
            bulletCfg_.fillB = c.at(2).get<int>();
        }
        if (b.contains("outlineColor")) {
            const auto& c = b["outlineColor"];
            bulletCfg_.outlineR = c.at(0).get<int>();
            bulletCfg_.outlineG = c.at(1).get<int>();
            bulletCfg_.outlineB = c.at(2).get<int>();
        }
        bulletCfg_.outlineThickness = b.value("outlineThickness", 2);
        bulletCfg_.vertices = b.value("vertices", 20);
        bulletCfg_.lifespan = b.value("lifespan", 30);
    }

    enemySpawnIntervalSecs_ =
        static_cast<float>(enemyCfg_.spawnInterval) / static_cast<float>(framerate_);

    spdlog::info("Config loaded from {}", path);
}

void PlayScene::handleEvent(const sf::Event& event) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        switch (key->code) {
        case sf::Keyboard::Key::Escape:
            manager_.changeScene(std::make_unique<MenuScene>(manager_, font_));
            return;
        case sf::Keyboard::Key::P:
            paused_ = !paused_;
            break;
        case sf::Keyboard::Key::Grave:
            showConsole_ = !showConsole_;
            break;
        default:
            break;
        }

        if (player_ != nullptr) {
            switch (key->code) {
            case sf::Keyboard::Key::W:
                player_->input->up = true;
                break;
            case sf::Keyboard::Key::A:
                player_->input->left = true;
                break;
            case sf::Keyboard::Key::S:
                player_->input->down = true;
                break;
            case sf::Keyboard::Key::D:
                player_->input->right = true;
                break;
            default:
                break;
            }
        }
    }

    if (const auto* key = event.getIf<sf::Event::KeyReleased>()) {
        if (player_ != nullptr) {
            switch (key->code) {
            case sf::Keyboard::Key::W:
                player_->input->up = false;
                break;
            case sf::Keyboard::Key::A:
                player_->input->left = false;
                break;
            case sf::Keyboard::Key::S:
                player_->input->down = false;
                break;
            case sf::Keyboard::Key::D:
                player_->input->right = false;
                break;
            default:
                break;
            }
        }
    }

    if (const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mouse->button == sf::Mouse::Button::Left && player_ != nullptr) {
            player_->input->shoot = true;
            spawnBullet(player_, sf::Vector2f(mouse->position));
        }
    }

    if (const auto* resize = event.getIf<sf::Event::Resized>()) {
        windowSize_ = resize->size;
    }
}

void PlayScene::update(sf::Time /*delta*/) {
    entities_.update();

    if (player_ == nullptr) {
        spawnPlayer();
    }

    if (!paused_) {
        sEnemySpawner();
        sMovement();
        sLifespan();
        sCollision();
    }

    if (showConsole_) {
        renderConsole();
    }

    currentFrame_++;
}

void PlayScene::render(sf::RenderWindow& window) {
    window.clear();

    for (auto& e : entities_.getEntities()) {
        e->shape->circle.setRotation(e->shape->circle.getRotation() +
                                     sf::degrees(e->transform->rotation /
                                                 static_cast<float>(framerate_)));
        window.draw(e->shape->circle);
    }

    scoreText_.setString(fmt::format("Score: {}", score_));
    window.draw(scoreText_);
}

// ── Systems ────────────────────────────────────────────────────────────────────

void PlayScene::sMovement() {
    for (auto& e : entities_.getEntities()) {
        if (e->input != nullptr) {
            e->transform->velocity = {0, 0};
            if (e->input->up) e->transform->velocity.y = -1;
            if (e->input->down) e->transform->velocity.y = 1;
            if (e->input->left) e->transform->velocity.x = -1;
            if (e->input->right) e->transform->velocity.x = 1;
            if (e->transform->velocity != sf::Vector2f{0.F, 0.F}) {
                e->transform->velocity = e->transform->velocity.normalized() *
                                         static_cast<float>(playerCfg_.speed);
            }
        }

        if (e->tag() == "Player") {
            if (e->transform->pos.x < 0)
                e->transform->pos.x = static_cast<float>(windowSize_.x) - 1.F;
            if (e->transform->pos.x > static_cast<float>(windowSize_.x))
                e->transform->pos.x = 1.F;
            if (e->transform->pos.y < 0)
                e->transform->pos.y = static_cast<float>(windowSize_.y) - 1.F;
            if (e->transform->pos.y > static_cast<float>(windowSize_.y))
                e->transform->pos.y = 1.F;
        }

        if (e->tag() == "Enemy") {
            float radius = e->shape->circle.getRadius();
            if (e->transform->pos.x >= static_cast<float>(windowSize_.x) - radius ||
                e->transform->pos.x < radius) {
                e->transform->pos.x -= e->transform->velocity.x;
                e->transform->velocity.x *= -1.F;
            }
            if (e->transform->pos.y >= static_cast<float>(windowSize_.y) - radius ||
                e->transform->pos.y <= radius) {
                e->transform->pos.y -= e->transform->velocity.y;
                e->transform->velocity.y *= -1.F;
            }
        }

        e->transform->pos += e->transform->velocity;
        e->shape->circle.setPosition(e->transform->pos);
    }
}

void PlayScene::sLifespan() {
    for (auto& e : entities_.getEntities()) {
        if (e->lifeSpan == nullptr) continue;
        if (e->lifeSpan->remaining <= 0) {
            e->destroy();
            continue;
        }
        e->lifeSpan->remaining--;

        float ratio = e->lifeSpan->remaining / e->lifeSpan->total;
        auto alpha = static_cast<std::uint8_t>(255U * 0.3F + ratio * (255U * 0.3F));

        auto fill = e->shape->circle.getFillColor();
        auto outline = e->shape->circle.getOutlineColor();
        e->shape->circle.setFillColor(sf::Color(fill.r, fill.g, fill.b, alpha));
        e->shape->circle.setOutlineColor(sf::Color(outline.r, outline.g, outline.b, alpha));
    }
}

void PlayScene::sCollision() {
    for (auto& e : entities_.getEntities("Enemy")) {
        for (auto& b : entities_.getEntities("Bullet")) {
            if ((e->transform->pos - b->transform->pos).length() <=
                e->collision->radius + b->collision->radius) {
                b->destroy();
                spawnSmallEnemies(e);
                score_ += e->score->score;
                e->destroy();
            }
        }
        for (auto& p : entities_.getEntities("Player")) {
            if ((e->transform->pos - p->transform->pos).length() <=
                e->collision->radius + p->collision->radius) {
                score_ -= e->score->score;
                p->destroy();
                player_ = nullptr;
                e->destroy();
                spawnSmallEnemies(e);
            }
        }
    }
}

void PlayScene::sEnemySpawner() {
    if (enemyTimer_.getElapsedTime().asSeconds() >= enemySpawnIntervalSecs_) {
        std::uniform_int_distribution<int> enemySpd(static_cast<int>(enemyCfg_.speedMin),
                                                    static_cast<int>(enemyCfg_.speedMax));
        std::uniform_int_distribution<int> enemyVert(enemyCfg_.verticesMin, enemyCfg_.verticesMax);
        std::uniform_int_distribution<int> enemyX(enemyCfg_.collisionRadius,
                                                  static_cast<int>(windowSize_.x) -
                                                      enemyCfg_.collisionRadius);
        std::uniform_int_distribution<int> enemyY(enemyCfg_.collisionRadius,
                                                  static_cast<int>(windowSize_.y) -
                                                      enemyCfg_.collisionRadius);
        std::uniform_real_distribution<float> enemyDir(0, 2 * kPi);

        auto speed = static_cast<float>(enemySpd(rng_));
        auto dir = enemyDir(rng_);

        spawnEnemy(sf::Vector2f(static_cast<float>(enemyX(rng_)),
                                static_cast<float>(enemyY(rng_))),
                   enemyVert(rng_),
                   sf::Vector2f(speed * std::cos(dir), speed * std::sin(dir)));
        enemyTimer_.restart();
    }
}

// ── Spawning ────────────────────────────────────────────────────────────────────

void PlayScene::spawnPlayer() {
    player_ = entities_.addEntity("Player");
    player_->shape = std::make_unique<cShape>(playerCfg_.shapeRadius, playerCfg_.vertices);
    player_->shape->circle.setFillColor(sf::Color(
        static_cast<std::uint8_t>(playerCfg_.fillR), static_cast<std::uint8_t>(playerCfg_.fillG),
        static_cast<std::uint8_t>(playerCfg_.fillB)));
    player_->shape->circle.setOrigin(
        {static_cast<float>(playerCfg_.shapeRadius), static_cast<float>(playerCfg_.shapeRadius)});
    player_->shape->circle.setOutlineColor(sf::Color(
        static_cast<std::uint8_t>(playerCfg_.outlineR),
        static_cast<std::uint8_t>(playerCfg_.outlineG),
        static_cast<std::uint8_t>(playerCfg_.outlineB)));
    player_->shape->circle.setOutlineThickness(static_cast<float>(playerCfg_.outlineThickness));
    player_->collision = std::make_unique<cCollision>(playerCfg_.collisionRadius);
    player_->input = std::make_unique<cInput>();
    player_->transform = std::make_unique<cTransform>(
        sf::Vector2f(static_cast<float>(windowSize_.x) / 2.F,
                     static_cast<float>(windowSize_.y) / 2.F),
        sf::Vector2f(0.F, 0.F));
    player_->shape->circle.setPosition(player_->transform->pos);
}

void PlayScene::spawnEnemy(sf::Vector2f pos, int vertices, sf::Vector2f velocity) {
    auto enemy = entities_.addEntity("Enemy");
    enemy->shape = std::make_unique<cShape>(enemyCfg_.shapeRadius, vertices);
    enemy->transform = std::make_unique<cTransform>(pos, velocity);
    enemy->collision = std::make_unique<cCollision>(enemyCfg_.collisionRadius);
    enemy->score = std::make_unique<cScore>(vertices * 100);

    enemy->shape->circle.setOrigin({static_cast<float>(enemyCfg_.shapeRadius),
                                    static_cast<float>(enemyCfg_.shapeRadius)});
    enemy->shape->circle.setFillColor(sf::Color::Black);
    enemy->shape->circle.setOutlineColor(sf::Color(
        static_cast<std::uint8_t>(enemyCfg_.outlineR), static_cast<std::uint8_t>(enemyCfg_.outlineG),
        static_cast<std::uint8_t>(enemyCfg_.outlineB)));
    enemy->shape->circle.setOutlineThickness(static_cast<float>(enemyCfg_.outlineThickness));
}

void PlayScene::spawnSmallEnemies(const entity_p& entity) {
    auto sides = entity->shape->circle.getPointCount();
    auto v = sf::Vector2f(0.F, -entity->transform->velocity.length());

    for (std::size_t i = 0; i < sides; i++) {
        auto degree = static_cast<float>(i) * (2 * kPi / static_cast<float>(sides));
        auto small = entities_.addEntity("sEnemy");
        float r = entity->shape->circle.getRadius();
        small->lifeSpan = std::make_unique<cLifeSpan>(static_cast<float>(framerate_) * 0.5F);
        small->shape = std::make_unique<cShape>(r / 5.F, static_cast<int>(sides));
        small->transform = std::make_unique<cTransform>(
            entity->transform->pos,
            sf::Vector2f(std::cos(degree) * v.x - std::sin(degree) * v.y,
                         std::sin(degree) * v.x + std::cos(degree) * v.y));
        small->shape->circle.setOutlineColor(sf::Color(
            static_cast<std::uint8_t>(enemyCfg_.outlineR),
            static_cast<std::uint8_t>(enemyCfg_.outlineG),
            static_cast<std::uint8_t>(enemyCfg_.outlineB)));
        small->shape->circle.setOutlineThickness(static_cast<float>(enemyCfg_.outlineThickness));
        small->shape->circle.setFillColor(sf::Color::Black);
        small->shape->circle.setOrigin({r / 5.F, r / 5.F});
    }
}

void PlayScene::spawnBullet(const entity_p& entity, sf::Vector2f mousePos) {
    auto bullet = entities_.addEntity("Bullet");

    bullet->transform = std::make_unique<cTransform>(
        entity->transform->pos,
        (mousePos - entity->transform->pos).normalized() * bulletCfg_.speed);
    bullet->shape = std::make_unique<cShape>(bulletCfg_.shapeRadius, bulletCfg_.vertices);
    bullet->collision = std::make_unique<cCollision>(bulletCfg_.collisionRadius);
    bullet->lifeSpan = std::make_unique<cLifeSpan>(static_cast<float>(bulletCfg_.lifespan));

    bullet->shape->circle.setFillColor(sf::Color(
        static_cast<std::uint8_t>(bulletCfg_.fillR), static_cast<std::uint8_t>(bulletCfg_.fillG),
        static_cast<std::uint8_t>(bulletCfg_.fillB)));
    bullet->shape->circle.setOutlineThickness(static_cast<float>(bulletCfg_.outlineThickness));
    bullet->shape->circle.setOutlineColor(sf::Color(
        static_cast<std::uint8_t>(bulletCfg_.outlineR),
        static_cast<std::uint8_t>(bulletCfg_.outlineG),
        static_cast<std::uint8_t>(bulletCfg_.outlineB)));
    bullet->shape->circle.setOrigin(
        {static_cast<float>(bulletCfg_.shapeRadius), static_cast<float>(bulletCfg_.shapeRadius)});
}

// ── Debug ───────────────────────────────────────────────────────────────────────

double PlayScene::getFramerate() {
    double elapsed = fpsTimer_.getElapsedTime().asSeconds();
    if (elapsed >= 0.1) {
        fpsFrameB_ = currentFrame_;
        fps_ = (fpsFrameB_ - fpsFrameA_) / elapsed;
        fpsFrameA_ = fpsFrameB_;
        fpsTimer_.restart();
    }
    return fps_;
}

void PlayScene::renderConsole() {
    ImGui::Begin("Entity Manager");
    ImGui::Text("FPS: %.1f", getFramerate());
    ImGui::Text("Score: %d", score_);
    for (auto& e : entities_.getEntities()) {
        ImGui::Text("%s: %zu", e->tag().c_str(), e->id());
    }
    ImGui::End();
}



