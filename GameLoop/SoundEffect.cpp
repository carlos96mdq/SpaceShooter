/***************************************************************************************************************************/
/* SoundEffect.cpp
/***************************************************************************************************************************/

#include "SoundEffect.h"

// Constructor
SoundEffect::SoundEffect(sf::SoundBuffer* sound_buffer)
	:sound(*sound_buffer)
{
	type = EntityType::SOUND;
	active = true;
}

// Play the sound stored
void SoundEffect::play()
{
	sound.play();
}

void SoundEffect::set_volume(float new_volume)
{
	sound.setVolume(new_volume);
}