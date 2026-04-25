#pragma once

#include "components.hpp"
#include <memory>
#include <string>

class Entity {
    friend class EntityManager;

    size_t m_id = 0;
    std::string m_tag = "default";
    bool m_active = true;

    Entity(std::string tag, size_t id) : m_id(id), m_tag(std::move(tag)) {}

public:
    std::unique_ptr<cTransform> transform;
    std::unique_ptr<cCollision> collision;
    std::unique_ptr<cInput> input;
    std::unique_ptr<cScore> score;
    std::unique_ptr<cShape> shape;
    std::unique_ptr<cLifeSpan> lifeSpan;

    [[nodiscard]] bool isActive() const { return m_active; }
    [[nodiscard]] const std::string& tag() const { return m_tag; }
    [[nodiscard]] size_t id() const { return m_id; }
    void destroy() { m_active = false; }
};

using entity_p = std::shared_ptr<Entity>;
