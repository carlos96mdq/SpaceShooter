/***************************************************************************************************************************/
/* Boss.cpp
/***************************************************************************************************************************/

#include "Boss.h"

// Constructor
Boss::Boss(sf::Texture* texture, sf::Vector2f* position)
: Enemy(texture)
{
	type = EntityType::BOSS;
	enemy_type = EnemyType::BOSS;
	state = BossState::ROTATING;
	life_level = LifeLevel::FULL;
	speed = 150.0f;
	max_life = 30;
	life = max_life;
	can_shoot = false;
	direction = DIRECTIONS[DOWN];
	rotation_factor = 1;
	degree_counter = 0.0f;
	random_tornadus = (rand() % 50 + 20) / 10.0f;
	random_attack = (rand() % 50 + 20) / 10.0f;
	set_sprite(texture);
	set_position(*position);
	initial_postion = *position;
}

// Set the spritesheet and the current sprite
void Boss::set_sprite(sf::Texture* texture)
{
	Sprite::set_sprite(texture);
	sprite_scale_factor = 1.0f;
	sprite_refresh_period = 0.3f;
	sprite_quantities = 42;
	sprite_per_row = 6;
	set_scale(sprite_scale_factor);

	// Get sprites from spritesheet
	set_sprites_from_spritesheet();
	sprite_index = 0;
	set_current_sprite(*sprites[sprite_index]);
}

// Move boss in a patron
void Boss::movement(float delta_time)
{
	switch (state)
	{
		case BossState::ROTATING:
		{
			// Moves in circles until complete a 360 degrees rotation. In that case do the same circle movement on the
			// other way around. The rotation_factor determines that way.
			float new_degrees = 80 * delta_time;
			MATH::rotate(direction, new_degrees * rotation_factor);
			degree_counter += new_degrees;
			if (degree_counter >= 360.0f)
			{
				rotation_factor = -rotation_factor;
				degree_counter = 0.0f;
				// Because the degree value will not be 360.0 but 360.x, a new position set needs to be done to overcome
				// any minival desviation
				set_position(initial_postion);
			}
			break;
		}
		case BossState::TORNADUS:
		case BossState::DEAD:
		{
			// Don't move until change state again
			if (direction != DIRECTIONS[NULL_DIR])
			{
				direction = DIRECTIONS[NULL_DIR];
			}
			break;
		}
		case BossState::ATTACKING:
		{
			// Don't move until change state again
			if (direction != DIRECTIONS[DOWN])
			{
				direction = DIRECTIONS[DOWN];
			}
			break;
		}
		case BossState::RETURNING:
		{
			// Don't move until change state again
			if (direction != DIRECTIONS[UP])
			{
				direction = DIRECTIONS[UP];
			}
			break;
		}
		default:
			break;
	}

	move(direction* speed* delta_time);
}

// Check the sprite time and entity state to change the current sprite and give a movement effect
void Boss::sprite_frame()
{
	if (change_sprite)
	{
		int min_sprite = life_level * 12;
		int max_sprite = min_sprite + 5;
		sprite_index++;

		if (state == BossState::ATTACKING)
		{
			min_sprite += 6;
			max_sprite += 6;
		}
		else if (state == BossState::DEAD)
		{
			min_sprite += 12;
			max_sprite += 12;
			sprite_scale_factor += 0.2f;
			sprite_refresh_period = 0.2f;

			if (sprite_index > max_sprite)
			{
				sprite_index = min_sprite;
				kill_entity();
			}
		}

		if (sprite_index < min_sprite || sprite_index > max_sprite)
		{
			sprite_index = min_sprite;
		}

		set_current_sprite(*sprites[sprite_index]);
		change_sprite = false;
	}
}

// Enemy shoots bullets in a patron
void Boss::shooting()
{
	if (can_shoot && state == BossState::TORNADUS)
	{
		sf::FloatRect rect = sprite.getGlobalBounds();
		shooting_position = sf::Vector2f(rect.left + rect.width / 2, rect.top + rect.height);
		shoot = true;
		can_shoot = false;
	}
}

// Increase active timers and handle timers events. All times are measured in seconds
void Boss::timers(float delta_time)
{
	sprite_timer += delta_time;

	// Change state
	if (state == BossState::ROTATING)
	{
		state_timer += delta_time;

		// Boss creates tornadus to attack
		if (state_timer > random_tornadus)
		{
			state = BossState::TORNADUS;
			random_attack -= state_timer;
			state_timer = 0.0;
			can_shoot = true;
			current_direction = direction;
			change_sprite = true;
			sprite_timer = 0.0;
		}
		// Boss flying forward to bump the player
		else if (state_timer > random_attack)
		{
			state = BossState::ATTACKING;
			random_tornadus -= state_timer;
			state_timer = 0.0;
			current_position = get_position();
			current_direction = direction;
			speed = 400;
			change_sprite = true;
			sprite_timer = 0.0;
		}
	}
	else if (state == TORNADUS)
	{
		state_timer += delta_time;

		// Boss starts rotating again after a time limit
		if (state_timer > 3.0)
		{
			state = BossState::ROTATING;
			state_timer = 0.0;
			random_tornadus = (rand() % 50 + 20) / 10.0f;
			direction = current_direction;
			change_sprite = true;
			sprite_timer = 0.0;
		}
	}
	else if (state == BossState::ATTACKING)
	{
		// Boss starts flying back after attacking
		if (get_position().y > WINDOW_HEIGHT)
		{
			state = BossState::RETURNING;
			change_sprite = true;
			sprite_timer = 0.0;
		}
	}
	else if (state == BossState::RETURNING)
	{
		// Boss starts rotating again after a distance is reached
		if (get_position().y < current_position.y)
		{
			state = BossState::ROTATING;
			state_timer = 0.0;
			random_attack = (rand() % 50 + 20) / 10.0f;
			set_position(current_position);
			direction = current_direction;
			speed = 150;
			change_sprite = true;
			sprite_timer = 0.0;
		}
	}

	// Change sprite
	if (sprite_timer >= sprite_refresh_period)
	{
		change_sprite = true;
		sprite_timer = 0.0;
	}
}

// Receive a damage value and discount it to boss life
void Boss::do_damage(int damage)
{
	life -= damage;

	if (life < (max_life / 3.0f))
	{
		life_level = LifeLevel::LITTE;
	}
	else if (life < (max_life * 2.0f / 3.0f))
	{
		life_level = LifeLevel::HALF;
	}

	if (life <= 0)
	{
		state = BossState::DEAD;
		change_sprite = true;
		sprite_timer = 0.0;
	}
}

// If needed, a true flag is returned
bool Boss::update(float delta_time)
{
	movement(delta_time);
	sprite_frame();
	shooting();
	timers(delta_time);
	return false;
}