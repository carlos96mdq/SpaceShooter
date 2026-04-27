/***************************************************************************************************************************/
/* Sprite.cpp
/***************************************************************************************************************************/

#include "Sprite.h"

// Destructor
Sprite::~Sprite()
{
	// Free heap memory
	for (auto &&sprite : sprites)
	{
		delete sprite;
	}
}

// Set the spritesheet and the current sprite
void Sprite::set_sprite(sf::Texture* texture)
{
	sprite_timer = 0.0;
	sprite_index = 0;
	change_sprite = false;
	sprite_scale_factor = 1.0f;
	sprite_refresh_period = 0.5f;
	sprite_quantities = 1;
	sprite_per_row = 0;
	set_texture(*texture);
	set_scale(sprite_scale_factor);
}

// Using the sprite parameters, cut the spritesheet and save each sprite
void Sprite::set_sprites_from_spritesheet()
{
	int sprites_per_row = sprite_per_row > 0 ? sprite_per_row : sprite_quantities;
	int rows = (int)ceilf(sprite_quantities / (float)sprites_per_row);

	sf::IntRect sprite_sheet(get_sprite_sheet_rect());

	for (int i = 0; i < sprite_quantities; i++)
	{
		int current_row = (int)floor(i / (float)sprites_per_row);
		int width = sprite_sheet.width / sprites_per_row;
		int height = sprite_sheet.height / rows;
		int left_border = sprite_sheet.left + (i - current_row * sprites_per_row) * width;
		int top_border = sprite_sheet.top + current_row * height;

		sprites.push_back(new sf::IntRect(left_border, top_border, width, height));
	}
}

// Draw sprite on screen
void Sprite::draw(sf::RenderWindow* window)
{
	window->draw(sprite);
}

// Rotate sprite
void Sprite::rotate_sprite(float angle)
{
	sprite.rotate(angle);
}

// Set textured used by the sprite
void Sprite::set_texture(const sf::Texture &texture)
{
	sprite.setTexture(texture);
}

// Set sprite position
void Sprite::set_position(sf::Vector2f new_position)
{
	sprite.setPosition(new_position);
}

// Set sprite position
void Sprite::set_position(float new_x, float new_y)
{
	sprite.setPosition(new_x, new_y);
}

// Set sprite scale, which is 1 by default
void Sprite::set_scale(float scale)
{
	sprite.setScale(scale, scale);
}

// Set sprite origin (reference to move and rotate sprite). By default, it is located at the top-left point of the sprite
void Sprite::set_origin(float x, float y)
{
	sprite.setOrigin(x, y);
}

// As the texture is a sprite sheet, a specific sprite needs to be selected
void Sprite::set_current_sprite(const sf::IntRect& new_sprite)
{
	sprite.setTextureRect(new_sprite);
}