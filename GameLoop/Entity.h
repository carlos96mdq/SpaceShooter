/***************************************************************************************************************************/
/* Entity.h
/* Defines and entity ingame. Any object ingame is an entity.
/***************************************************************************************************************************/

#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "GlobalMethods.h"

// Entity is used as a base class, as any object is an entity but and object derived from an entity
class Entity
{
protected:
	uint32_t id;
	EntityType type;
	bool active;
	bool alive;
public:
	Entity() { id = 0; type = EntityType::NORMAL; active = false; alive = true; };
	virtual ~Entity() {};
	void assign_id(uint32_t new_id) { id = new_id; };
	void activate_entity(bool is_active) { active = is_active; };
	void kill_entity() {alive = false;};
	uint32_t get_id() const { return id; };
	EntityType get_type() const { return type; };
	bool is_active() const { return active; }
	bool is_alive() const { return alive; }
	virtual bool update(float delta_time)=0;
};

