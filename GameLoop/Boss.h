/***************************************************************************************************************************/
/* Boss.h
/* Boss derived from Enemy class
/***************************************************************************************************************************/

#pragma once

#include "Enemy.h"

enum BossState { ROTATING=0, TORNADUS, ATTACKING, RETURNING, DEAD };
enum LifeLevel { FULL=0, HALF, LITTE };

class Boss : public Enemy
{
protected:
	LifeLevel life_level;
	int rotation_factor;
	float degree_counter;
	float random_tornadus;
	float random_attack;
	int life;
	int max_life;
	sf::Vector2f initial_postion;
	sf::Vector2f current_position;
	sf::Vector2f current_direction;
	virtual void set_sprite(sf::Texture* texture) override;
	virtual void movement(float delta_time) override;
	virtual void sprite_frame() override;
	virtual void shooting() override;
	virtual void timers(float delta_time) override;
public:
	Boss(sf::Texture* texture, sf::Vector2f* position);
	~Boss() {PRINT("Boss destructor")};
	void do_damage(int damage);
	virtual bool update(float delta_time) override;
	int get_life() const { return life; };
};

