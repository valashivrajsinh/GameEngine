#include "EntityManager.h"
#include <algorithm>
EntityManager::EntityManager() : m_totalEntities(0) { }

void EntityManager::update()
{
    //add entities from entitiesToAdd to proper location
    //add them to the vector of all entities
    //add them to he vector inside the map,with tag as a key
    //remove dead entities from the all entities
    for (auto& e : m_entitiesToAdd) {
        m_entities.push_back(e);
        m_entityMap[e->tag()].push_back(e);
        cout<<"Entity "<<e->tag()<<" added!!";
    }
    m_entitiesToAdd.clear();

    // Remove dead entities from the main entity list FIRST
    removeDeadEntities(m_entities);

    // Then, clean up the entity map to avoid iterating over dead entities
    for (auto& [tag, entityVec] : m_entityMap) {
        removeDeadEntities(entityVec);
    }
}

void EntityManager::removeDeadEntities(std::vector<std::shared_ptr<Entity>>& entityVec) {
    auto before = entityVec.size();
    entityVec.erase(
        std::remove_if(entityVec.begin(), entityVec.end(),
            [](std::shared_ptr<Entity>& e) {
                if (!e->isAlive()) {
                    std::cout << "Removing entity ID: " << e->id() << std::endl;
                    return true;
                }
                return false;
            }),
        entityVec.end()
    );
    auto after = entityVec.size();
    if (before != after) {
        std::cout << "Removed " << (before - after) << " entities!\n";
    }
}


shared_ptr<Entity> EntityManager:: addEntity(const string & tag)
{
    auto entity = shared_ptr<Entity> (new Entity(m_totalEntities++,tag));

    if (!entity) {
        std::cerr << "Failed to allocate memory for entity!" << std::endl;
        return nullptr;
    }


    m_entitiesToAdd.push_back(entity);
    std::cout << "Entity created with tag: " << tag << std::endl;

    return entity;
}

const EntityVec& EntityManager::getEntities()
{
    return m_entities;
}

const EntityVec & EntityManager:: getEntities(const string& tag)
{
    auto it = m_entityMap.find(tag);
    if (it != m_entityMap.end()) {
        return it->second;
    }
    static EntityVec empty;  // Prevents returning a dangling reference
    return empty; 
}

void EntityManager::clear()
{
    m_entities.clear();        // Clear the main entity list
    m_entityMap.clear();       // Clear the entity map
    m_entitiesToAdd.clear();   // Clear entities waiting to be added
    m_totalEntities = 0;       // Reset the entity counter if necessary

    std::cout << "All entities cleared!\n";
}
