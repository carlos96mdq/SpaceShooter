/***************************************************************************************************************************/
/* SoundEffect.h
/* Any Entity that needs to be played as a sound effect is a SoundEffect
/***************************************************************************************************************************/

#pragma once

#include "Entity.h"

class SoundEffect : public Entity
{
protected:
	sf::Sound sound;
public:
	SoundEffect(sf::SoundBuffer* sound_buffer);
	virtual ~SoundEffect() {};
	virtual bool update(float delta_time) override { return false; };
	void play();
	void set_volume(float new_volume);
	const sf::Sound& get_sound() const { return sound; };
	bool is_playing() const { return sound.getStatus() == sf::SoundSource::Status::Playing? true : false; };
};

