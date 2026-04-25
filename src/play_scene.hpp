#pragma once

#include "scene.hpp"
#include "entity_manager.hpp"
#include "xoshiro.hpp"

#include <SFML/Graphics.hpp>
#include <random>

struct PlayerConfig {
    int shapeRadius = 32;
    int collisionRadius = 32;
    int fillR = 5;
    int fillG = 5;
    int fillB = 5;
    int outlineR = 255;
    int outlineG = 0;
    int outlineB = 0;
    int outlineThickness = 4;
    int vertices = 8;
    float speed = 5;
};

struct EnemyConfig {
    int shapeRadius = 32;
    int collisionRadius = 32;
    int outlineR = 0;
    int outlineG = 255;
    int outlineB = 0;
    int outlineThickness = 2;
    int verticesMin = 3;
    int verticesMax = 8;
    int lifespan = 90;
    int spawnInterval = 90;
    float speedMin = 2;
    float speedMax = 9;
};

struct BulletConfig {
    int shapeRadius = 10;
    int collisionRadius = 10;
    int fillR = 255;
    int fillG = 255;
    int fillB = 255;
    int outlineR = 255;
    int outlineG = 255;
    int outlineB = 255;
    int outlineThickness = 2;
    int vertices = 20;
    int lifespan = 30;
    float speed = 20;
};

class PlayScene : public Scene {
public:
    PlayScene(SceneManager& manager, sf::Font& font);

    void handleEvent(const sf::Event& event) override;
    void update(sf::Time delta) override;
    void render(sf::RenderWindow& window) override;

private:
    PlayerConfig playerCfg_;
    EnemyConfig enemyCfg_;
    BulletConfig bulletCfg_;
    int framerate_ = 60;

    EntityManager entities_;

    entity_p player_ = nullptr;
    int score_ = 0;
    int currentFrame_ = 0;
    bool paused_ = false;
    bool showConsole_ = false;
    sf::Vector2u windowSize_{1280, 720};

    sf::Clock enemyTimer_;
    float enemySpawnIntervalSecs_ = 1.5F;
    sf::Clock fpsTimer_;
    int fpsFrameA_ = 0;
    int fpsFrameB_ = 0;
    double fps_ = 0;

    Xoshiro::Xoshiro256PP rng_;
    std::random_device rd_;

    sf::Text scoreText_;

    static constexpr float kPi = 3.14159F;

    void loadConfig(const std::string& path);

    void spawnPlayer();
    void spawnEnemy(sf::Vector2f pos, int vertices, sf::Vector2f velocity);
    void spawnSmallEnemies(const entity_p& entity);
    void spawnBullet(const entity_p& entity, sf::Vector2f mousePos);
    void sMovement();
    void sLifespan();
    void sCollision();
    void sEnemySpawner();

    void renderConsole();
    double getFramerate();
};
