/***************************************************************************************************************************/
/* EntityManager.cpp
/***************************************************************************************************************************/

#include "EntityManager.h"

// Static definitions
EntityManager* EntityManager::instance = nullptr;
std::list<Entity*> EntityManager::entities;

// Singleton initialization
EntityManager* EntityManager::get_instance()
{
	if(instance == nullptr)
	{
		instance = new EntityManager();
	}
	return instance;
}

// Gets list container with all entities references
std::list<Entity*> EntityManager::get_entities()
{
	return entities;
}

// Gets reference to entity
Entity* EntityManager::get_entity(uint32_t id) const
{
	for(auto const& entity : entities)
	{
		uint32_t entity_id = entity->get_id();
		if(entity_id == id)
		{
			return entity;
		}
	}
	return nullptr;
}

// Adds a new entity to the list and assign it a new id
uint32_t EntityManager::add_entity(Entity* entity)
{
	// Get an free id or just create a new one
	uint32_t new_id = next_id;
	if (!free_ids.empty())
	{
		new_id = free_ids.front();
		free_ids.pop();
	}
	else
	{
		next_id++;
	}
	entity->assign_id(new_id);
	entities.push_back(entity);
	return new_id;
}

// Removes an entity from the list
void EntityManager::remove_entity(uint32_t id)
{
	for(auto entity : entities)
	{
		uint32_t entity_id = entity->get_id();
		if(entity_id == id)
		{
			delete entity;
			entities.remove(entity);
			free_ids.push(entity_id);
			break;
		}
	}
}

// Cleans all entities from memory
void EntityManager::clear()
{
	for(auto const& entity : entities)
	{
		delete entity;
	}
	entities.clear();
}