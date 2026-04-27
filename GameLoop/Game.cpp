/***************************************************************************************************************************/
/* Game.h
/* Main manager of the game. It has references to all managers and entities, and manages the game flow
/***************************************************************************************************************************/

#include "Game.h"

// Look and play a sound effect stored in sound_effects_map. If it isn't found, do nothing
void Game::play_sound_effect(const std::string& sound_name)
{
	auto it = sound_effects_map.find(sound_name);

	if (it != sound_effects_map.end())
	{
		uint32_t sound_entity_id = it->second;
		SoundEffect* sound_effect = dynamic_cast<SoundEffect*>(EntityManager::get_instance()->get_entity(sound_entity_id));
		if (sound_effect != nullptr)
		{
			sound_effect->play();
		}
	}
	else
	{
		// The sound isn't stored with that name, but maybe has a suffix _# so they can be overplay
		for (const auto& sound_data : sound_effects_map)
		{
			const std::string& sound_effect_name = sound_data.first;
			if (sound_effect_name.rfind(sound_name, 0) == 0)
			{
				uint32_t sound_entity_id = sound_data.second;
				SoundEffect* sound_effect = dynamic_cast<SoundEffect*>(EntityManager::get_instance()->get_entity(sound_entity_id));
				if (sound_effect != nullptr)
				{
					// Now check that the sound isn't being played. Otherwise try to find other. If all sounds are being play,
					// just don't play it (player may be already soffocated by sounds)
					if (!(sound_effect->is_playing()))
					{
						sound_effect->play();
						break;
					}
				}
			}
		}
	}
}

// Look for an inactive bullet in the bullets pool and try to activate and posisionate it. Return true if found and activated
bool Game::activate_entity_from_poll(EntityType entity_type, const sf::Vector2f& new_position)
{
	EntityManager* entity_manager = EntityManager::get_instance();
	if (entity_manager == nullptr)
	{
		return false;
	}

	std::vector<uint32_t>* bullets =
		(entity_type == EntityType::PLAYER_BULLET) ? &player_bullets_pool :
		(entity_type == EntityType::ENEMY_BULLET) ? &enemies_bullets_pool :
		nullptr;

	if (bullets)
	{
		for (uint32_t bullet_id : *bullets)
		{
			if (Entity* bullet_entity = entity_manager->get_entity(bullet_id))
			{
				if (!(bullet_entity->is_active()))
				{
					if (Movable* bullet = dynamic_cast<Movable*>(bullet_entity))
					{
						bullet->set_position(new_position);
						bullet->activate_entity(true);
						return true;
					}
				}
			}
		}
	}
	return false;
}

// Process all players inputs and handle them
void Game::process_input()
{
	// Create the event handler
	sf::Event event;

	// Get all the events of the event queue
	while (window.pollEvent(event))
	{
		// Handle the event
		switch (event.type)
		{
			// Close window button clicked with mouse
			case sf::Event::Closed:
				window.close();
				break;
			
			// Keyboard key pressed (only one event once you press a key)
			case sf::Event::KeyPressed:
				// Pause key
				if (event.key.code == sf::Keyboard::P && level_index != 0 && !(gameplay_flags & Flags::PLAYER_DIED))
				{
					gameplay_flags ^= Flags::GAME_PAUSED;
				}
				break;
			
			default:
				break;
		}
	}

	// Start game
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && level_index == 0)
	{
		level_index = 1;
		gameplay_flags |= Flags::LEVEL_CHANGED;
	}
	
}

// Update all entities and managers, including player and enemies
void Game::update(float delta_time)
{
	// If player die, a timer starts to give the player a smooth transition to the level reset
	if (gameplay_flags & Flags::PLAYER_DIED)
	{
		player_died_timer += delta_time;

		// Enemies keep moving until first timer
		if (player_died_timer >= 3.0 && !(gameplay_flags & Flags::GAME_PAUSED))
		{
			gameplay_flags |= Flags::GAME_PAUSED;
			if (gameplay_flags & Flags::GAME_OVER)
			{
				EntityManager::get_instance()->add_entity(new Text(ResourceManager::get_instance()->get_font("arial_font"), "Game Over", sf::Vector2f(WINDOW_WIDTH - WINDOW_WIDTH / 2, WINDOW_HEIGHT - WINDOW_HEIGHT / 2), 2));
			}
			else
			{
				EntityManager::get_instance()->add_entity(new Text(ResourceManager::get_instance()->get_font("arial_font"), "You lose a life", sf::Vector2f(WINDOW_WIDTH - WINDOW_WIDTH / 2, WINDOW_HEIGHT - WINDOW_HEIGHT / 2), 2));
			}
		}
		// Still showing message until time limit is reached
		else if (player_died_timer >= 6.0)
		{
			gameplay_flags |= Flags::LEVEL_CHANGED;
			gameplay_flags &= ~Flags::PLAYER_DIED;
			player_died_timer = 0.0;

			// If all lives are lost is game over and go back to main menu
			if (gameplay_flags & Flags::GAME_OVER)
			{
				gameplay_flags &= ~Flags::GAME_OVER;
				level_index = 0;
				score = 0;
				lives = 3;
			}
		}
	}
	// If boss dies, a timer starts to give the player a smooth transition to the win screen and main menu
	else if (gameplay_flags & Flags::BOSS_DIED)
	{
		boss_died_timer += delta_time;

		// Enemies keep moving until first timer
		if (boss_died_timer >= 3.0 && !(gameplay_flags & Flags::GAME_PAUSED))
		{
			gameplay_flags |= Flags::GAME_PAUSED;
			EntityManager::get_instance()->add_entity(new Text(ResourceManager::get_instance()->get_font("arial_font"), "You Win!\nScore: " + std::to_string(score), sf::Vector2f(WINDOW_WIDTH - WINDOW_WIDTH / 2, WINDOW_HEIGHT - WINDOW_HEIGHT / 2), 2));
		}
		// Still showing message until time limit is reached
		else if (boss_died_timer >= 6.0)
		{
			gameplay_flags |= Flags::LEVEL_CHANGED;
			gameplay_flags &= ~Flags::BOSS_DIED;
			boss_died_timer = 0.0;
			level_index = 0;
			score = 0;
			lives = 3;
		}
	}
	
	// If a new level is loaded, some things need to be cleaned
	if (gameplay_flags & Flags::LEVEL_CHANGED)
	{
		// Clear flags
		gameplay_flags &= ~(Flags::PLAYER_DIED | Flags::BOSS_DIED | Flags::GAME_PAUSED | Flags::LEVEL_CHANGED);

		// Clean all entities ingame and ready to spawn, and set all level things
		SpawnManager::get_instance()->clear_timers();
		SpawnManager::get_instance()->clear_enemies();
		EntityManager::get_instance()->clear();
		SpawnManager::get_instance()->set_level(level_index);

		// Stop playing the game music
		ResourceManager::get_instance()->get_music("main_music")->stop();

		// Clean vectors
		backgrounds_list.clear();
		sound_effects_map.clear();
		player_bullets_pool.clear();
		enemies_bullets_pool.clear();

		// Reset indexes
		background_index = 0;
		
		// Create level scenary
		switch (level_index)
		{
			case 0:
			{
				EntityManager::get_instance()->add_entity(new FixedSprite(ResourceManager::get_instance()->get_texture("main_menu_sprite"), sf::Vector2f(0, 10)));
				EntityManager::get_instance()->add_entity(new Text(ResourceManager::get_instance()->get_font("arial_font"), "Press Enter to start!", sf::Vector2f(WINDOW_WIDTH - WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - WINDOW_HEIGHT * 0.3f), 2.0f));
				EntityManager::get_instance()->add_entity(new Text(ResourceManager::get_instance()->get_font("arial_font"), "Use w,a,s,d to move", sf::Vector2f(WINDOW_WIDTH - WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - WINDOW_HEIGHT * 0.2f), 1.5f));
				EntityManager::get_instance()->add_entity(new Text(ResourceManager::get_instance()->get_font("arial_font"), "Use k to attack and p to pause", sf::Vector2f(WINDOW_WIDTH - WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - WINDOW_HEIGHT * 0.15f), 1.5f));
				break;
			}
			case 1:
			{
				// Create backgrounds
				backgrounds_list.push_back(EntityManager::get_instance()->add_entity(new Background(ResourceManager::get_instance()->get_texture("background_1_sprite"), sf::Vector2f(0, WINDOW_HEIGHT))));
				backgrounds_list.push_back(EntityManager::get_instance()->add_entity(new Background(ResourceManager::get_instance()->get_texture("background_2_sprite"), sf::Vector2f(0, -1))));
				backgrounds_list.push_back(EntityManager::get_instance()->add_entity(new Background(ResourceManager::get_instance()->get_texture("background_3_sprite"), sf::Vector2f(0, -1))));
				EntityManager::get_instance()->get_entity(backgrounds_list[0])->activate_entity(true);
				
				// Create sound effects
				SoundEffect* temp_sound = new SoundEffect(ResourceManager::get_instance()->get_sound("player_bullet_sound"));
				temp_sound->set_volume(20.0f);
				sound_effects_map.emplace("player_bullet_sound", EntityManager::get_instance()->add_entity(temp_sound));
				
				temp_sound = new SoundEffect(ResourceManager::get_instance()->get_sound("player_explosion_sound"));
				temp_sound->set_volume(50.0f);
				sound_effects_map.emplace("player_explosion_sound", EntityManager::get_instance()->add_entity(temp_sound));
				
				temp_sound = new SoundEffect(ResourceManager::get_instance()->get_sound("enemy_explosion_sound"));
				temp_sound->set_volume(50.0f);
				sound_effects_map.emplace("enemy_explosion_sound", EntityManager::get_instance()->add_entity(temp_sound));
				
				temp_sound = new SoundEffect(ResourceManager::get_instance()->get_sound("enemy_suicide_explosion_sound"));
				temp_sound->set_volume(40.0f);
				sound_effects_map.emplace("enemy_suicide_explosion_sound_1", EntityManager::get_instance()->add_entity(temp_sound));

				temp_sound = new SoundEffect(ResourceManager::get_instance()->get_sound("enemy_suicide_explosion_sound"));
				temp_sound->set_volume(40.0f);
				sound_effects_map.emplace("enemy_suicide_explosion_sound_2", EntityManager::get_instance()->add_entity(temp_sound));

				// Create entities pools
				for (size_t i = 0; i < 10; i++)
				{
					player_bullets_pool.push_back(EntityManager::get_instance()->add_entity(new PlayerBullet(ResourceManager::get_instance()->get_texture("player_bullet_sprite"), sf::Vector2f(0, 0))));
					enemies_bullets_pool.push_back(EntityManager::get_instance()->add_entity(new EnemyBullet(ResourceManager::get_instance()->get_texture("enemy_bullet_sprite"), sf::Vector2f(0, 0))));
				}

				ResourceManager::get_instance()->get_music("main_music")->play();

				break;
			}
			default:
				break;
		}

		if (level_index > 0)
		{
			// Create player
			EntityManager::get_instance()->add_entity(new Player(ResourceManager::get_instance()->get_texture("player_sprite"), sf::Vector2f(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2)));

			// Set lives in GUI
			int counter = 0;
			while (counter < lives)
			{
				EntityManager::get_instance()->add_entity(new FixedSprite(ResourceManager::get_instance()->get_texture("player_life_sprite"), sf::Vector2f(counter * 70.0f + 5.0f, WINDOW_HEIGHT - 60.0f)));
				counter++;
			}

			// Set score in GUI
			EntityManager::get_instance()->add_entity(new Score(ResourceManager::get_instance()->get_font("arial_font"), score, sf::Vector2f(WINDOW_WIDTH - 100.0f, WINDOW_HEIGHT - 55.0f)));
		}
	}
	
	// Only do these actions if the game is unpaused
	if (!(gameplay_flags & Flags::GAME_PAUSED))
	{
		if (level_index > 0)
		{
			// By default tr to created a new background,unless at least there is still a background covering the screen
			gameplay_flags |= Flags::CHANGE_BACKGROUND;

			SpawnManager::get_instance()->update(delta_time);
		}

		// Update all entities
		for (Entity* const& entity: EntityManager::get_entities())
		{
			if (entity->is_active())
			{
				bool flag;
				flag = entity->update(delta_time);

				// Some entities return an active flag
				if (flag)
				{
					switch (entity->get_type())
					{
						// Player notifies that is already dead
						case EntityType::PLAYER:
						{
							entity->kill_entity();
							lives--;
							gameplay_flags |= Flags::PLAYER_DIED;
							if (lives <= 0)
							{
								gameplay_flags |= Flags::GAME_OVER;
							}
							break;
						}
						// True if there is a background keep covering the top screen
						case EntityType::BACKGROUND:
						{
							gameplay_flags &= ~Flags::CHANGE_BACKGROUND;
							break;
						}
						default:
							break;
					}
				}

				// The score needs to be updated
				if ((gameplay_flags & Flags::SCORE_CHANGED) && dynamic_cast<Score*>(entity))
				{
					dynamic_cast<Score*>(entity)->set_score(score);
					gameplay_flags &= ~Flags::SCORE_CHANGED;
				}
			}
		}

		// Change the background if needed
		if (gameplay_flags & Flags::CHANGE_BACKGROUND)
		{
			background_index++;
			if (background_index >= backgrounds_list.size())
			{
				background_index = 0;
			}

			Entity* entity = EntityManager::get_instance()->get_entity(backgrounds_list[background_index]);
			Background* next_background = dynamic_cast<Background*>(entity);
			if (next_background != nullptr)
			{
				next_background->set_position(sf::Vector2f(0.0f, 0.0f));
				next_background->activate_entity(true);
			}
			else
			{
				gameplay_flags |= Flags::STOP_PROGRAM;
			}
			
			// The current background has to be kept activate, because it still on screen. The backgrounds checks
			// that if it is out of screen just go to sleep
			gameplay_flags &= ~Flags::CHANGE_BACKGROUND;
		}
	}
}

// Check if any entity has shot a bullet and create that bullet entity
void Game::shooting_events()
{
	if (level_index > 0)
	{
		EntityManager* entity_manager = EntityManager::get_instance();
		ResourceManager* resource_manager = ResourceManager::get_instance();

		for (Entity* const& entity: EntityManager::get_entities())
		{
			if (entity->is_active())
			{
				switch (entity->get_type())
				{
					case EntityType::PLAYER:
					{
						Shooter* player = dynamic_cast<Shooter*>(entity);
						if (player != nullptr && player->is_shooting())
						{
							player->already_shot();

							// Now try to get an inactive bullet from pool
							if (activate_entity_from_poll(EntityType::PLAYER_BULLET, player->get_shooting_position()))
							{
								play_sound_effect("player_bullet_sound");
							}
						}
						break;
					}
					case EntityType::ENEMY:
					{
						Enemy* enemy = dynamic_cast<Enemy*>(entity);
						if (enemy != nullptr && enemy->is_shooting())
						{
							enemy->already_shot();
							if (enemy->get_enemy_type() == EnemyType::ENEMY3)
							{
								activate_entity_from_poll(EntityType::ENEMY_BULLET, enemy->get_shooting_position());
							}
						}
						break;
					}
					case EntityType::BOSS:
					{
						Enemy* enemy = dynamic_cast<Enemy*>(entity);
						if (enemy != nullptr && enemy->is_shooting())
						{
							enemy->already_shot();
							activate_entity_from_poll(EntityType::ENEMY_BULLET, enemy->get_shooting_position());
							activate_entity_from_poll(EntityType::ENEMY_BULLET, enemy->get_shooting_position() + sf::Vector2f(100.0, 0));
							activate_entity_from_poll(EntityType::ENEMY_BULLET, enemy->get_shooting_position() + sf::Vector2f(-100.0, 0));
						}
						break;
					}
				}
			}
		}
	}
}

// Check all the important collisions and handle the results
void Game::collision_events()
{
	if (level_index > 0)
	{
		std::list<Entity*> entities = EntityManager::get_entities();
		EntityManager* entity_manager = EntityManager::get_instance();
		
		for (Entity* const& entity : entities)
		{
			if (entity->is_active())
			{
				switch (entity->get_type())
				{
					// Check player collisions with enemies or enemies bullets
					case EntityType::PLAYER:
					{
						Player* player = dynamic_cast<Player*>(entity);
						if (player != nullptr && player->is_alive())
						{
							// Check player collision with other entities
							sf::FloatRect my_rect = player->get_sprite_rect();
							for (Entity* const& col_entity : entities)
							{
								if (col_entity->is_active()
									&& (col_entity->get_type() == EntityType::ENEMY_BULLET
										|| col_entity->get_type() == EntityType::ENEMY
										|| col_entity->get_type() == EntityType::BOSS)
									&& dynamic_cast<Sprite*>(col_entity)->get_sprite_rect().intersects(my_rect))
								{
									player->shot();
									play_sound_effect("player_explosion_sound");

									if (col_entity->get_type() == EntityType::ENEMY || col_entity->get_type() == EntityType::ENEMY_BULLET)
									{
										col_entity->kill_entity();
									}
								}
							}
						}
						break;
					}
					// Check player bullets collisions with enemies and sum points!
					case EntityType::PLAYER_BULLET:
					{
						PlayerBullet* player_bullet = dynamic_cast<PlayerBullet*>(entity);
						if (player_bullet != nullptr)
						{
							// Check if bullet get out of screen
							if (player_bullet->get_sprite_rect().top < 0)
							{
								entity->activate_entity(false);
							}
							else
							{
								sf::FloatRect my_rect = player_bullet->get_sprite_rect();
								for (Entity* const& col_entity : entities)
								{
									// Check collision with enemies only
									if (Enemy* enemy = dynamic_cast<Enemy*>(col_entity))
									{
										if (enemy->is_active() && enemy->get_sprite_rect().intersects(my_rect))
										{
											// Add enemy points to player score
											switch (enemy->get_enemy_type())
											{
												case EnemyType::ENEMY1:
												{
													score += 3;
													gameplay_flags |= Flags::SCORE_CHANGED;
													enemy->kill_entity();
													play_sound_effect("enemy_explosion_sound");
													break;
												}
												case EnemyType::ENEMY2:
												{
													if (enemy->get_state() != Enemy2State::EXPLODING)
													{
														score += 2;
														gameplay_flags |= Flags::SCORE_CHANGED;
														enemy->kill_entity();
														play_sound_effect("enemy_explosion_sound");
													}
													break;
												}
												case EnemyType::ENEMY3:
												{
													score += 1;
													gameplay_flags |= Flags::SCORE_CHANGED;
													enemy->kill_entity();
													play_sound_effect("enemy_explosion_sound");
													break;
												}
												case EnemyType::BOSS:
												{
													if (Boss* boss = dynamic_cast<Boss*>(enemy))
													{
														boss->do_damage(1);
														if (boss->get_life() <= 0)
														{
															//boss->kill_entity();
															play_sound_effect("enemy_explosion_sound");
															score += 20;
															gameplay_flags |= (Flags::SCORE_CHANGED | Flags::BOSS_DIED);
														}
													}
												}
												default:
													break;
											}

											// Deactivate bullet (go back to pool)
											player_bullet->activate_entity(false);
										}
									}
								}
							}
						}
						break;
					}
					// Check enemy collisions
					case EntityType::ENEMY:
					{
						Enemy* enemy = dynamic_cast<Enemy*>(entity);
						if (enemy != nullptr)
						{
							// Check if enemy get out of screen
							if (enemy->get_sprite_rect().top > WINDOW_HEIGHT)
							{
								entity->kill_entity();
								break;
							}
							// Special checks for special entities
							else if (Enemy2* enemy2 = dynamic_cast<Enemy2*>(enemy))
							{
								if (enemy2->get_state() == Enemy2State::START_EXPLOSION)
								{
									play_sound_effect("enemy_suicide_explosion_sound");
									break;
								}
								else if (enemy2->get_state() == Enemy2State::EXPLODED)
								{
									entity->kill_entity();
									break;
								}
							}
						}
						break;
					}
					
					// Check enemy bullets collisions
					case EntityType::ENEMY_BULLET:
					{
						EnemyBullet* enemy_bullet = dynamic_cast<EnemyBullet*>(entity);
						if (enemy_bullet != nullptr)
						{
							// Check if bullet get out of screen
							if (enemy_bullet->get_sprite_rect().top > WINDOW_HEIGHT || enemy_bullet->get_sprite_rect().top < 0)
							{
								entity->activate_entity(false);
							}
						}
						break;
					}
					default:
						break;
				}
			}
		}
	}
}

// Check the spawn manager for new enemies
void Game::spawning_events()
{
	if (level_index > 0)
	{
		EntityManager* entity_manager = EntityManager::get_instance();
		ResourceManager* resource_manager = ResourceManager::get_instance();
		SpawnManager* spawn_manager = SpawnManager::get_instance();
		std::queue<NewEnemyData*> enemies_to_spawn = SpawnManager::get_enemies();

		// Spawn new enemies
		if (spawn_manager->get_enemy_spawner_flag())
		{
			spawn_manager->enemy_already_spawned();

			// While there are enemies to spawn, spawn them
			while (!enemies_to_spawn.empty())
			{
				EnemyType enemy_type = enemies_to_spawn.front()->enemy_type;
				switch (enemy_type)
				{
					case EnemyType::ENEMY1:
					{
						entity_manager->add_entity(new Enemy1(resource_manager->get_texture("enemy1_sprite"), enemies_to_spawn.front()->position));
						break;
					}
					case EnemyType::ENEMY2:
					{
						entity_manager->add_entity(new Enemy2(resource_manager->get_texture("enemy2_sprite"), enemies_to_spawn.front()->position));
						break;
					}
					case EnemyType::ENEMY3:
					{
						entity_manager->add_entity(new Enemy3(resource_manager->get_texture("enemy3_sprite"), enemies_to_spawn.front()->position));
						break;
					}
					case EnemyType::BOSS:
					{
						entity_manager->add_entity(new Boss(resource_manager->get_texture("boss_sprite"), enemies_to_spawn.front()->position));
						break;
					}
					default:
						break;
				}
				enemies_to_spawn.pop();
			}
			// As the enemies_to_spawn is a copy, the true queue needs to be clean
			spawn_manager->clear_enemies();
		}
	}
}

// Destroy all entities that are marked to be destroyed
void Game::destroyer()
{
	for (Entity* const& entity: EntityManager::get_entities())
	{
		if (!entity->is_alive())
		{
			EntityManager::get_instance()->remove_entity(entity->get_id());
		}
	}
}

// Draw all objects on window
void Game::render()
{
	window.clear();

	// Draw the background
	for (Entity* const& entity : EntityManager::get_entities())
	{
		if (entity->is_active() && entity->get_type() == EntityType::BACKGROUND)
		{
			Sprite* sprite = dynamic_cast<Sprite*>(entity);
			if (sprite != nullptr)
			{
				sprite->draw(&window);
			}
		}
	}

	// Draw all players and npc sprites
	for (Entity* const& entity : EntityManager::get_entities())
	{
		if (entity->is_active() && entity->get_type() != EntityType::BACKGROUND && entity->get_type() != EntityType::GUI)
		{
			Sprite* sprite = dynamic_cast<Sprite*>(entity);
			if (sprite != nullptr)
			{
				sprite->draw(&window);
			}
		}
	}

	// Draw GUI elements
	for (Entity* const& entity : EntityManager::get_entities())
	{
		if (entity->is_active() && entity->get_type() == EntityType::GUI)
		{
			Sprite* sprite = dynamic_cast<Sprite*>(entity);
			if (sprite != nullptr)
			{
				sprite->draw(&window);
			}
			else
			{
				Text* text = dynamic_cast<Text*>(entity);
				if (text != nullptr)
				{
					text->draw(&window);
				}
			}
		}
	}
	
	window.display();
}

// Initialize game windows and important entities
bool Game::init()
{
	ResourceManager* resource_manager = ResourceManager::get_instance();
	EntityManager* entity_manager = EntityManager::get_instance();

	// Initialize pseudo-randomizer
	srand((unsigned int)time(0));
	
	// Initialize score and lives
	score = 0;
	lives = 3;

	// Initialize flags
	gameplay_flags = 0;

	// Initialize timers
	player_died_timer = 0.0;

	// Set level 0 (main menu)
	level_index = 0;
	gameplay_flags |= Flags::LEVEL_CHANGED;
	background_index = 0;

	// Create game window
	window.create(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Space Shooter");

	// Load all game resources
	bool correct_init = false;

	correct_init = resource_manager->load_textures();
	if (!correct_init)
	{
		PRINT("ERROR LOADING TEXTURES");
		return false;
	}

	correct_init = resource_manager->load_fonts();
	if (!correct_init)
	{
		PRINT("ERROR LOADING FONTS");
		return false;
	}

	correct_init = resource_manager->load_sounds();
	if (!correct_init)
	{
		PRINT("ERROR LOADING SOUNDS");
		return false;
	}

	correct_init = resource_manager->load_musics();
	if (!correct_init)
	{
		PRINT("ERROR LOADING MUSIC");
		return false;
	}

	return true;
}

// Main gameloop
void Game::loop()
{
	sf::Clock clock;
	
	// Verify if the game window still running and ejecute all the fram verifications and updates
	while (window.isOpen())
	{
		sf::Time delta_time = clock.restart();
		process_input();
		update(delta_time.asSeconds());
		shooting_events();
		collision_events();
		spawning_events();
		destroyer();
		render();

		if (gameplay_flags & Flags::STOP_PROGRAM)
		{
			break;
		}
	}
}

// Called when the main gameloop finishes
void Game::stop()
{
	EntityManager::get_instance()->clear();
	ResourceManager::get_instance()->clear();
}
