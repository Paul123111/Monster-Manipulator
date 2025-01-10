#ifndef SoundHolder_h
#define SoundHolder_h

#include <map>
#include <string>
#include <SFML/Audio.hpp>

class SoundHolder
{
private:
	std::map<std::string, sf::SoundBuffer> m_Buffers; // A map holding pairs of String and SoundBuffer
	static SoundHolder* m_s_Instance; // Pointer to the singleton

public:
	SoundHolder(); // constructor
	static sf::SoundBuffer& GetBuffer(std::string const& filename); // retrieve buffer for a filename
	//static void StopAudio();

};

#endif