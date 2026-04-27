/***************************************************************************************************************************/
/* EntityManager.h
/* Manages all entities, as a singleton
/***************************************************************************************************************************/

#pragma once

#include "Constants.h"
#include "Entity.h"

class EntityManager
{
private:
	static EntityManager* instance;
	static std::list<Entity*> entities;
	uint32_t next_id;
	std::queue<uint32_t> free_ids;
	EntityManager() { next_id = 0; };
	virtual ~EntityManager() {};
public:
	static EntityManager* get_instance();
	static std::list<Entity*> get_entities();
	Entity* get_entity(uint32_t id) const;
	uint32_t add_entity(Entity* entity);
	void remove_entity(uint32_t id);
	size_t get_count() const { return entities.size(); };
	void clear();
};

