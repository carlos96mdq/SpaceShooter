/***************************************************************************************************************************/
/* Enemy2.cpp
/***************************************************************************************************************************/

#include "Enemy2.h"

// Constructor
Enemy2::Enemy2(sf::Texture* texture, sf::Vector2f* position)
	: Enemy(texture), state_times{ 2.0f, 1.0f}
{
	enemy_type = EnemyType::ENEMY2;
	speed = 150.0f;
	change_direction = false;

	set_sprite(texture);
	set_position(*position);
	if (get_position().x > WINDOW_WIDTH)
	{
		direction = DIRECTIONS[LEFT];
		state = Enemy2State::GOLEFT;
	}
	else
	{
		direction = DIRECTIONS[RIGHT];
		state = Enemy2State::GORIGHT;
	}
}

// Set the spritesheet and the current sprite
void Enemy2::set_sprite(sf::Texture* texture)
{
	Sprite::set_sprite(texture);
	sprite_scale_factor = 0.2f;
	sprite_refresh_period = 0.3f;
	sprite_quantities = 19;
	sprite_per_row = 10;
	set_scale(sprite_scale_factor);

	// Set new state time values
	float t_rand = (rand() % 10) / 10.0f;
	state_times[0] += t_rand;

	set_sprites_from_spritesheet();
	sprite_index = 0;
	set_current_sprite(*sprites[sprite_index]);
}

// Move enemy in a patron
void Enemy2::movement(float delta_time)
{
	if (change_direction)
	{
		switch (state)
		{
		case Enemy2State::START_EXPLOSION:
		case Enemy2State::EXPLODING:
		case Enemy2State::EXPLODED:
			direction = DIRECTIONS[NULL_DIR];
			break;

		case Enemy2State::GOLEFT:
			direction = DIRECTIONS[LEFT];
			break;

		case Enemy2State::GORIGHT:
			direction = DIRECTIONS[RIGHT];
			break;

		default:
			break;
		}
		change_direction = false;
	}
	move(direction * speed * delta_time);
}

// Check the sprite time and entity state to change the current sprite
void Enemy2::sprite_frame()
{
	if (change_sprite)
	{
		if (state == Enemy2State::GOLEFT || state == Enemy2State::GORIGHT)
		{
			sprite_index++;
			if (sprite_index > 9)
			{
				sprite_index = 0;
			}
		}
		// State exploding
		else if (state == Enemy2State::START_EXPLOSION)
		{
			if (sprite_scale_factor <= 0.2f)
			{
				sprite_scale_factor = 0.6f;
				set_scale(sprite_scale_factor);
			}
			sprite_index = 10;
		}
		else if (state == Enemy2State::EXPLODING)
		{
			sprite_index++;
			if (sprite_index < 11)
			{
				sprite_index = 11;
			}

			if (sprite_index >= sprite_quantities)
			{
				sprite_index = sprite_quantities - 1;
				state = Enemy2State::EXPLODED;
			}
		}
		set_current_sprite(*sprites[sprite_index]);
		change_sprite = false;
	}
}

// Increase active timers and handle timers events. All times are measured in seconds
void Enemy2::timers(float delta_time)
{
	state_timer += delta_time;
	sprite_timer += delta_time;

	if (state == Enemy2State::GOLEFT || state == Enemy2State::GORIGHT)
	{
		// Check if state has to be changed, otherwise, just advance to next sprite
		if (state_timer > state_times[0])
		{
			state = Enemy2State::START_EXPLOSION;
			state_timer = 0.0f;
			change_direction = true;
			change_sprite = true;
			sprite_timer = 0.0f;
		}
		else if (sprite_timer >= sprite_refresh_period)
		{
			change_sprite = true;
			sprite_timer = 0.0f;
		}
	}
	else if (state == Enemy2State::START_EXPLOSION)
	{
		state = Enemy2State::EXPLODING;
		change_sprite = true;
		sprite_timer = 0.0f;
	}
	else if (state == Enemy2State::EXPLODING)
	{
		if (sprite_timer >= sprite_refresh_period)
		{
			change_sprite = true;
			sprite_timer = 0.0f;
		}
	}
}

// If needed, a true flag is returned
bool Enemy2::update(float delta_time)
{
	movement(delta_time);
	sprite_frame();
	timers(delta_time);
	return false;
}