/***************************************************************************************************************************/
/* Enemy.h
/* A base class for player enemies
/***************************************************************************************************************************/

#pragma once

#include "Movable.h"
#include "Shooter.h"

class Enemy : public Movable, public Shooter
{
protected:
	EnemyType enemy_type;
	sf::Vector2f direction;
	unsigned int state;
	float state_timer;
	virtual void movement(float delta_time)=0;
	virtual void sprite_frame()=0;
	virtual void shooting()=0;
	virtual void timers(float delta_time)=0;
public:
	Enemy(sf::Texture* texture);
	virtual ~Enemy() {};
	EnemyType get_enemy_type() const { return enemy_type; }
	unsigned int get_state() const { return state; }
};
