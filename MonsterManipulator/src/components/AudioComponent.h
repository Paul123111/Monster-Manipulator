#ifndef AudioComponent_h
#define AudioComponent_h

#include <SFML/Audio.hpp>
#include <string>
#include "IComponent.h"

class AudioComponent : public IComponent
{
private:
	sf::SoundBuffer soundBuffer;
	sf::Sound sound;

public:
	~AudioComponent() {
		sound.stop(); 
	};
	AudioComponent(std::string filename);
	AudioComponent(const AudioComponent& audio);
	void play();

};

#endif