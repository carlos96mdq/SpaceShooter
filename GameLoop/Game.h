/***************************************************************************************************************************/
/* Game.h
/* Main manager of the game. It has references to all managers and entities, and manages the game flow
/***************************************************************************************************************************/

#pragma once

#include "Constants.h"
#include "EntityManager.h"
#include "ResourceManager.h"
#include "SpawnManager.h"
#include "Background.h"
#include "Player.h"
#include "PlayerBullet.h"
#include "Enemy1.h"
#include "Enemy2.h"
#include "Enemy3.h"
#include "EnemyBullet.h"
#include "Boss.h"
#include "FixedSprite.h"
#include "Score.h"
#include "SoundEffect.h"

enum Flags {
	CHANGE_BACKGROUND = 1 << 0,
	SCORE_CHANGED = 1 << 1,
	LEVEL_CHANGED = 1 << 2,
	GAME_PAUSED = 1 << 3,
	GAME_OVER = 1 << 4,
	PLAYER_DIED = 1 << 5,
	BOSS_DIED = 1 << 6,
	STOP_PROGRAM = 1 << 7
};

class Game
{
private:
	sf::RenderWindow window;
	unsigned int score;
	int lives;
	uint16_t gameplay_flags;
	float player_died_timer;
	float boss_died_timer;
	int level_index;
	std::vector<uint32_t> backgrounds_list;
	int background_index;
	std::unordered_map<std::string, uint32_t> sound_effects_map;
	std::vector<uint32_t> player_bullets_pool;
	std::vector<uint32_t> enemies_bullets_pool;
	void play_sound_effect(const std::string &sound_name);
	bool activate_entity_from_poll(EntityType entity_type, const sf::Vector2f &new_position);
	void process_input();
	void update(float delta_time);
	void shooting_events();
	void collision_events();
	void spawning_events();
	void destroyer();
	void render();
public:
	Game() { PRINT("Game::Game"); };
	virtual ~Game() { PRINT("Game::~Game"); };
	bool init();
	void loop();
	void stop();
};