/***************************************************************************************************************************/
/* Enemy3.cpp
/***************************************************************************************************************************/

#include "Enemy3.h"

// Constructor
Enemy3::Enemy3(sf::Texture* texture, sf::Vector2f* position)
	: Enemy(texture)
{
	enemy_type = EnemyType::ENEMY3;
	speed = 500.0f;
	change_direction = false;
	direction = DIRECTIONS[NULL_DIR];
	set_sprite(texture);
	set_position(*position);
}

// Set the spritesheet and the current sprite
void Enemy3::set_sprite(sf::Texture* texture)
{
	Sprite::set_sprite(texture);
	sprite_scale_factor = 1.0f;
	sprite_refresh_period = 0.3f;
	sprite_quantities = 8;
	set_scale(sprite_scale_factor);

	set_sprites_from_spritesheet();
	sprite_index = 4;
	set_current_sprite(*sprites[sprite_index]);
}

// Move enemy in a patron
void Enemy3::movement(float delta_time)
{
	if (change_direction)
	{
		switch (state)
		{
		case Enemy3State::IDLE:
			direction = DIRECTIONS[NULL_DIR];
			break;

		case Enemy3State::MOVING:
			direction = DIRECTIONS[DOWN];
			break;

		default:
			break;
		}
		change_direction = false;
	}
	move(direction * speed * delta_time);
}

// Check the sprite time and entity state to change the current sprite and give a movement effect
void Enemy3::sprite_frame()
{
	if (change_sprite)
	{
		sprite_index++;
		if (state == Enemy3State::MOVING)
		{
			if (sprite_index > 3)
			{
				sprite_index = 0;
			}
		}
		else
		{
			if (sprite_index > 7)
			{
				sprite_index = 4;
			}
		}
		set_current_sprite(*sprites[sprite_index]);
		change_sprite = false;
	}
}

// Enemy shoots bullets in a patron
void Enemy3::shooting()
{
	if (can_shoot && state == Enemy3State::IDLE)
	{
		sf::FloatRect rect = sprite.getGlobalBounds();
		shooting_position = sf::Vector2f(rect.left + rect.width / 2, rect.top + rect.height);
		shoot = true;
		can_shoot = false;
	}
}

// Increase active timers and handle timers events. All times are measured in seconds
void Enemy3::timers(float delta_time)
{
	if (state == Enemy3State::IDLE)
	{
		state_timer += delta_time;
		if (state_timer > 3.0)
		{
			state = Enemy3State::MOVING;
			state_timer = 0;
			change_direction = true;
		}
	}

	sprite_timer += delta_time;
	if (sprite_timer >= sprite_refresh_period)
	{
		change_sprite = true;
		sprite_timer = 0.0;
	}
}

// If needed, a true flag is returned
bool Enemy3::update(float delta_time)
{
	movement(delta_time);
	sprite_frame();
	shooting();
	timers(delta_time);
	return false;
}