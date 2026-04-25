#pragma once

#include <SFML/Graphics.hpp>

struct Component {};

struct cTransform : Component {
    sf::Vector2f pos = {0.F, 0.F};
    sf::Vector2f velocity = {0.F, 0.F};
    float rotation = 360.F;
    cTransform(sf::Vector2f p, sf::Vector2f v, float r = 180) : pos(p), velocity(v), rotation(r) {}
};

struct cShape : Component {
    sf::CircleShape circle;
    cShape(float r, int v) {
        circle.setRadius(r);
        circle.setPointCount(static_cast<std::size_t>(v));
    }
};

struct cCollision : Component {
    float radius = 0;
    cCollision(float r) : radius(r) {}
};

struct cScore : Component {
    int score = 0;
    cScore(int s) : score(s) {}
};

struct cLifeSpan : Component {
    float remaining = 0;
    float total = 0;
    cLifeSpan(float t) : remaining(t), total(t) {}
};

struct cInput : Component {
    bool up = false;
    bool left = false;
    bool right = false;
    bool down = false;
    bool shoot = false;
};
