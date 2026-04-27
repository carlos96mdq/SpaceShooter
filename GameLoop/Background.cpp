/***************************************************************************************************************************/
/* Background.cpp
/***************************************************************************************************************************/

#include "Background.h"

// Constructor
Background::Background(sf::Texture* texture, sf::Vector2f position)
{
	type = EntityType::BACKGROUND;
	speed = 15.0f;
	direction = DIRECTIONS[DOWN];
	set_sprite(texture);
	sprite_scale_factor = 1.0f;
	set_scale(sprite_scale_factor);
	set_position(position);
}

// Needs to be overriden from Movable parent class because the position set has to be done based on sprite down-left point
void Background::set_position(sf::Vector2f new_position)
{
	set_origin((float)get_sprite_sheet_rect().left, (float)get_sprite_sheet_rect().height);
	Sprite::set_position(new_position.x, new_position.y);
}

// If needed, a true flag is returned
bool Background::update(float delta_time)
{
	// Move backgorund sprite to give a dynamic feeling
	move(direction * speed * delta_time);
	
	// If the background is out of screen, disactivate it
	if (get_sprite_rect().top > WINDOW_HEIGHT)
	{
		activate_entity(false);
	}

	// Return false if not cover the screen completely. Because multiple backgrounds can be activate, only if all of them not cover
	// the total screen, a new background is created
	if (get_sprite_rect().top >= -1)
	{
		return false;
	}
	else
	{
		return true;
	}
}