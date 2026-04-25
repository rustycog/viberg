#include "entity_manager.hpp"

void EntityManager::update() {
    std::erase_if(m_entities, [](entity_p p) { return !p->isActive(); });
    for (auto& [key, value] : m_entityMap) {
        std::erase_if(value, [](entity_p p) { return !p->isActive(); });
    }

    for (auto& e : m_entitiesToAdd) {
        m_entities.push_back(e);
        m_entityMap[e->tag()].push_back(e);
    }
    m_entitiesToAdd.clear();
}

entity_p EntityManager::addEntity(const std::string& tag) {
    auto e = entity_p(new Entity(tag, m_totalEntities++));
    m_entitiesToAdd.push_back(e);
    return e;
}

EntityVec& EntityManager::getEntities() { return m_entities; }

EntityVec& EntityManager::getEntities(const std::string& tag) { return m_entityMap[tag]; }
