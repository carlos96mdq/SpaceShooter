/***************************************************************************************************************************/
/* Enemy3.h
/* Enemy derived from Enemy class
/***************************************************************************************************************************/

#pragma once

#include "Enemy.h"

enum Enemy3State { IDLE = 0, MOVING};

class Enemy3 : public Enemy
{
private:
	bool change_direction;
	virtual void set_sprite(sf::Texture* texture) override;
	virtual void movement(float delta_time) override;
	virtual void sprite_frame() override;
	virtual void shooting() override;
	virtual void timers(float delta_time) override;
public:
	Enemy3(sf::Texture* texture, sf::Vector2f* position);
	virtual ~Enemy3() {};
	virtual bool update(float delta_time) override;
};

