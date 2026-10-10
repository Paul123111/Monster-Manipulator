#include "AudioComponent.h"
#include "../holders/SoundHolder.h"
#include <iostream>

AudioComponent::AudioComponent(std::string filename) {
	soundBuffer = SoundHolder::GetBuffer(filename);
	//std::cout << soundBuffer.getDuration().asMilliseconds();
	sound.setBuffer(soundBuffer);
}

//AudioComponent::~AudioComponent() {
//	sound.stop();
//}

AudioComponent::AudioComponent(const AudioComponent& audio) {
	soundBuffer = audio.soundBuffer;
	sound.setBuffer(soundBuffer);
}

void AudioComponent::play() {
	sound.play();
}