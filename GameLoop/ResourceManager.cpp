/***************************************************************************************************************************/
/* ResourceManager.cpp
/***************************************************************************************************************************/

#include "ResourceManager.h"

// Static definitions
ResourceManager* ResourceManager::instance = nullptr;
std::unordered_map<std::string, sf::Texture*> ResourceManager::textures;
std::unordered_map<std::string, sf::Font*> ResourceManager::fonts;
std::unordered_map<std::string, sf::SoundBuffer*> ResourceManager::sounds;
std::unordered_map<std::string, sf::Music*> ResourceManager::musics;

// Singleton initialization
ResourceManager* ResourceManager::get_instance()
{
	if(instance == nullptr)
	{
		instance = new ResourceManager();
	}
	return instance;
}

// Get map container with all textures loaded inside
std::unordered_map<std::string, sf::Texture*> ResourceManager::get_textures()
{
	return textures;
}

// Get map container with all fonts loaded inside
std::unordered_map<std::string, sf::Font*> ResourceManager::get_fonts()
{
	return fonts;
}

// Get map container with all sounds loaded inside
std::unordered_map<std::string, sf::SoundBuffer*> ResourceManager::get_sounds()
{
	return sounds;
}

// Get map container with all musics loaded inside
std::unordered_map<std::string, sf::Music*> ResourceManager::get_musics()
{
	return musics;
}

// Load in graphic memory all the game textures
bool ResourceManager::load_textures()
{
	bool correct_init {true};
	sf::Texture* temp_texture {};

	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/player_sprite.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("player_sprite", temp_texture);
	}
	
	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/player_bullet_sprite.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("player_bullet_sprite", temp_texture);
	}
	
	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/enemy_bullet_sprite.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("enemy_bullet_sprite", temp_texture);
	}
	
	
	
	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/enemy1_sprite.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("enemy1_sprite", temp_texture);
	}
	
	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/enemy2_sprite.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("enemy2_sprite", temp_texture);
	}

	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/enemy3_sprite.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("enemy3_sprite", temp_texture);
	}
	
	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/boss_sprite.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("boss_sprite", temp_texture);
	}
	
	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/background_1.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("background_1_sprite", temp_texture);
	}
	
	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/background_2.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("background_2_sprite", temp_texture);
	}
	
	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/background_3.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("background_3_sprite", temp_texture);
	}
	
	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/player_life.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("player_life_sprite", temp_texture);
	}
	
	temp_texture = new sf::Texture;
	if (!temp_texture->loadFromFile("resources/main_menu_background.png"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		textures.emplace("main_menu_sprite", temp_texture);
	}
	
	temp_texture = nullptr;
	if (correct_init)
	{
		PRINT("Correct init");
	}
	else
	{
		PRINT("Incorrect init");
	}
	
	return correct_init;
}

// Load in heap memory all the game fonts
bool ResourceManager::load_fonts()
{
	bool correct_init {true};
	sf::Font* temp_font {};

	temp_font = new sf::Font;
	if (!temp_font->loadFromFile("resources/arial.ttf"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		fonts.emplace("arial_font", temp_font);
	}
	
	temp_font = nullptr;
	return correct_init;
}

// Load in heap memory all the game sounds
bool ResourceManager::load_sounds()
{
	bool correct_init {true};
	sf::SoundBuffer* temp_sound {};

	temp_sound = new sf::SoundBuffer;
	if (!temp_sound->loadFromFile("resources/player_bullet_sound.wav"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		sounds.emplace("player_bullet_sound", temp_sound);
	}

	temp_sound = new sf::SoundBuffer;
	if (!temp_sound->loadFromFile("resources/player_explosion_sound.wav"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		sounds.emplace("player_explosion_sound", temp_sound);
	}

	temp_sound = new sf::SoundBuffer;
	if (!temp_sound->loadFromFile("resources/enemy_explosion_sound.wav"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		sounds.emplace("enemy_explosion_sound", temp_sound);
	}

	temp_sound = new sf::SoundBuffer;
	if (!temp_sound->loadFromFile("resources/enemy_suicide_explosion_sound.wav"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		sounds.emplace("enemy_suicide_explosion_sound", temp_sound);
	}
	
	temp_sound = nullptr;
	return correct_init;
}

// Connect an audio class to an audio file (the music is not preloaded in memory, is read at real time)
bool ResourceManager::load_musics()
{
	bool correct_init {true};
	sf::Music* temp_music {};

	temp_music = new sf::Music;
	if (!temp_music->openFromFile("resources/main_music.wav"))
	{
		std::cout << "ERROR" << std::endl;
		correct_init = false;
	}
	else
	{
		temp_music->setLoop(true);
		temp_music->setVolume(10.0);
		musics.emplace("main_music", temp_music);
	}
	
	temp_music = nullptr;
	return correct_init;
}

// Cleans all texture from memory
void ResourceManager::clear()
{
	// Clean textures
	for(auto const& texture : textures)
	{
		delete texture.second;
	}
	textures.clear();

	// Clean fonts
	for(auto const& font : fonts)
	{
		delete font.second;
	}
	fonts.clear();

	// Clean sounds
	for(auto const& sound : sounds)
	{
		delete sound.second;
	}
	sounds.clear();

	// Clean musics
	for(auto const& music : musics)
	{
		delete music.second;
	}
	musics.clear();
}
