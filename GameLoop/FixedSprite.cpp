/***************************************************************************************************************************/
/* FixedSprite.cpp
/***************************************************************************************************************************/

#include "FixedSprite.h"

// Constructor
FixedSprite::FixedSprite(sf::Texture* texture, sf::Vector2f position, float scale)
{
	active = true;
	type = EntityType::GUI;
	sprite_scale_factor = scale;
	set_sprite(texture);
	set_scale(sprite_scale_factor);
	set_position(position);
}
