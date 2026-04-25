#pragma once

#include "entity.hpp"
#include <map>
#include <vector>

using EntityVec = std::vector<entity_p>;
using EntityMap = std::map<std::string, EntityVec>;

class EntityManager {
public:
    EntityManager() = default;

    void update();
    entity_p addEntity(const std::string& tag);
    EntityVec& getEntities();
    EntityVec& getEntities(const std::string& tag);

private:
    EntityVec m_entities;
    EntityMap m_entityMap;
    EntityVec m_entitiesToAdd;
    size_t m_totalEntities = 0;
};
