/***************************************************************************************************************************/
/* FixedSprite.h
/* Fixed sprites that doesn't update or move. Used for lives, statics backgrounds, etc...
/***************************************************************************************************************************/

#pragma once

#include "Sprite.h"

class FixedSprite : public Sprite
{
public:
	FixedSprite(sf::Texture* texture, sf::Vector2f position, float scale=1.0f);
	~FixedSprite() {};
	virtual bool update(float delta_time) override { return false; };
};

