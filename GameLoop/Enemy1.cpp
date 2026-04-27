/***************************************************************************************************************************/
/* Enemy1.cpp
/***************************************************************************************************************************/

#include "Enemy1.h"

// Constructor
Enemy1::Enemy1(sf::Texture* texture, sf::Vector2f* position)
	: Enemy(texture)
{
	enemy_type = EnemyType::ENEMY1;
	set_sprite(texture);
	set_position(*position);
	if (get_position().x > WINDOW_WIDTH)
	{
		direction = DIRECTIONS[DOWN_LEFT];
	}
	else
	{
		direction = DIRECTIONS[DOWN_RIGHT];
	}
}

// Set the spritesheet and the current sprite
void Enemy1::set_sprite(sf::Texture* texture)
{
	Sprite::set_sprite(texture);
	sprite_quantities = 6;
	sprite_per_row = 3;
	set_sprites_from_spritesheet();

	// We get a random meteor and size
	int random_int = rand();
	sprite_scale_factor = 0.1f + 0.1f * ((float)random_int / RAND_MAX);
	sprite_index = random_int % sprite_quantities;
	speed = 300.0f + 150.0f * ((float)random_int / RAND_MAX);
	set_scale(sprite_scale_factor);
	set_current_sprite(*sprites[sprite_index]);
}

// Move enemy in a patron
void Enemy1::movement(float delta_time)
{
	rotate_sprite(speed * delta_time);
	move(direction * speed * delta_time);
}

// Check the sprite time and entity state to change the current sprite and give a movement effect
void Enemy1::sprite_frame()
{}

// Increase active timers and handle timers events. All times are measured in seconds
void Enemy1::timers(float delta_time)
{}

// If needed, a true flag is returned
bool Enemy1::update(float delta_time)
{
	movement(delta_time);
	return false;
}