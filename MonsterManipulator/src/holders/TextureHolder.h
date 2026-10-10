#ifndef TextureHolder_H
#define TextureHolder_H
#include <SFML/Graphics.hpp>
#include <map>

using namespace sf;

class TextureHolder {
public:
	TextureHolder(); // constructor
	static Texture& GetTexture(std::string const& filename); // retrieve texture for a filename
	static Texture& GetTexture(std::string const& filename, IntRect intRect); // retrieve texture for a filename

private:
	std::map<std::string, Texture> m_Textures; // A map holding pairs of String and texture
	static TextureHolder* m_s_Instance; // Pointer to the singleton
};

#endif //TextureHolder_H