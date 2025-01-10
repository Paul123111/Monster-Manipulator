#include "SoundHolder.h"
#include <assert.h>

SoundHolder* SoundHolder::m_s_Instance = nullptr;

SoundHolder::SoundHolder() {
	assert(m_s_Instance == nullptr);
	m_s_Instance = this;
}

sf::SoundBuffer& SoundHolder::GetBuffer(std::string const& filename) {
	// Get a reference to the m_Buffers map using the m_s_Instance pointer
	auto& m = m_s_Instance->m_Buffers;

	// Create an iterator and search m for the passed in filename
	auto keyValuePair = m.find(filename);

	if (keyValuePair != m.end()) {
		// if found return the buffer
		return keyValuePair->second;
	} // if
	else {
		// Create a new key value pair using the filename
		auto& buffer = m[filename];
		// Load the buffer from the file into map beside its filename
		buffer.loadFromFile(filename);
		return buffer;
	}
}

//static void SoundHolder::StopAudio() {
//	auto& m = m_s_Instance->m_Buffers;
//	for (sf::SoundBuffer* soundBuffer: m) {
//		soundBuffer->
//	}
//}