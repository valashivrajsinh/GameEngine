#pragma once

#include "Entity.h"
#include <vector>
#include <map>
using namespace std;

typedef vector<shared_ptr<Entity>>  EntityVec;
typedef map<string,EntityVec>       EntityMap;

class EntityManager
{
    EntityVec   m_entities;
    EntityVec   m_entitiesToAdd;
    EntityMap   m_entityMap;
    size_t      m_totalEntities = 0;
    

    void removeDeadEntities(EntityVec & vec);

    public:

        EntityManager();

        void update();
        void clear();

        shared_ptr<Entity> addEntity (const string & tag );
        const EntityVec & getEntities();
        const EntityVec & getEntities(const string & tag);
};
