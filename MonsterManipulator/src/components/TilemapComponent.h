#ifndef TilemapComponent_h
#define TilemapComponent_h

#include <SFML/Graphics.hpp>
#include "IComponent.h"
#include <string>

using namespace sf;

class TilemapComponent : public IComponent
{
public:
	void createBackground(IntRect& intRect);
	TilemapComponent(int tileSize, int tileTypes, int totalRandom, std::string filename);
	TilemapComponent(int tileSize, int tileTypes, int totalRandom, Texture& texture);
	void Render(RenderWindow& window);

private:
	Texture m_Texture;
	VertexArray rVA;

	const int TILE_SIZE = 64;
	const int TILE_TYPES = 2;
	const int TOTAL_RANDOM = 128;

};

#endif