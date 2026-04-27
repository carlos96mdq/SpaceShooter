#pragma once
/***************************************************************************************************************************/
/* Enemy2.h
/* Enemy derived from Enemy class
/***************************************************************************************************************************/

#include "Enemy.h"

enum Enemy2State { GORIGHT = 0, GOLEFT, START_EXPLOSION, EXPLODING, EXPLODED };

class Enemy2 : public Enemy
{
private:
	bool change_direction;
	std::vector<float> state_times;
	virtual void set_sprite(sf::Texture* texture) override;
	virtual void movement(float delta_time) override;
	virtual void sprite_frame() override;
	virtual void shooting() override {};
	virtual void timers(float delta_time) override;
public:
	Enemy2(sf::Texture* texture, sf::Vector2f* position);
	virtual ~Enemy2() {};
	virtual bool update(float delta_time) override;
};