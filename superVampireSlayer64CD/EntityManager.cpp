
#include "EntityManager.h"
#include "Entity.h"
EntityManager::EntityManager(){}

EntityManager::~EntityManager() 
{
    // Free pointers in vector
    for (Entity * pEntity : m_vecEntities)
    {
        delete pEntity;
        pEntity = nullptr;
    }
    m_vecEntities.clear();
}

void EntityManager::update() 
{
  // Add all the entities that are pending

  for (Entity * pEntity : m_vecEntitiesToAdd)
  {
    // Add it to the vector of all entities
    m_vecEntities.push_back(pEntity);

    // Add it to the entity map in the correct place
    // map[key] will create an element at 'key' if it does not already exist
    // therefore we are not in danger of adding to a vector that doesn't exist
    m_mapEntities[pEntity->getTag()].push_back(pEntity);
  }

  // Clear the temporary vector since we have added everything
  m_vecEntitiesToAdd.clear();

  // Clean up dead entities in all vectors
  removeDeadEntities(m_vecEntities);

  for (auto &kv: m_mapEntities) 
  {
    // kv is a key-value pair contained in the map
    //    key   (kv.first):  the getTag string
    //    value (kv.second): the vector storing entities
    removeDeadEntities(kv.second);
  }
}

void EntityManager::removeDeadEntities(EntityVec & a_vecEntities)
{
  // Use std::remove_if to remove dead entities
  // probably not the fastest solution, but it is safe
    a_vecEntities.erase(std::remove_if(a_vecEntities.begin(), a_vecEntities.end(),
                           [](const Entity * entity) { return !entity->isActive(); }),
        a_vecEntities.end());
}

Entity * EntityManager::addEntity(const std::string & a_strTag)
{
  // Creat the entity pointer and increase the number of entities
  Entity * entity = new Entity(m_nTotalEntities++, a_strTag);

  // Add it to the vector of entities that will be added on next update() call
  m_vecEntitiesToAdd.push_back(entity);

  // Return the shared pointer to the entity
  return entity;
}

EntityVec &EntityManager::getEntities() 
{
  return m_vecEntities;
}

EntityVec &EntityManager::getEntities(const std::string & a_strTag)
{
  // Return the vector in the map where all the entities with the same tag live
  return m_mapEntities[a_strTag];
}
