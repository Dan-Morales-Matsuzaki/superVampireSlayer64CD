#pragma once

#include "Entity.h"

#include <vector>
#include <map>
#include <memory>

typedef std::vector<Entity *> EntityVec;

class EntityManager
{
        EntityVec                          m_vecEntities;           // All entities
        EntityVec                          m_vecEntitiesToAdd;      // Entities to add next update
        std::map<std::string, EntityVec>   m_mapEntities;           // Map from entity getTag to vectors
        size_t                             m_nTotalEntities = 0;    // Total entities created

        // Helper function to avoid repeated code
        void removeDeadEntities(EntityVec &a_vecEntities);

    public:
        EntityManager();
        ~EntityManager();

        void update();

        Entity * addEntity(const std::string & a_strTag);

        EntityVec &getEntities();
        EntityVec &getEntities(const std::string & a_strType);
};
