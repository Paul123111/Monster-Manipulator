#ifndef ground_hpp
#define ground_hpp

#include <SFML/Graphics.hpp>
#include "../components/TilemapComponent.h"

using namespace sf;

class Ground {
private:
	//Texture m_Texture;
	//Sprite m_Sprite;
	IntRect m_IntRect;
	TilemapComponent m_tilemap;
	bool m_Droppable; // allows player to drop through ground with down key

public:
	Ground(IntRect intRect, Texture& texture, bool droppable);
	const FloatRect getIntRect();
	const bool getDroppable();
	TilemapComponent& getTilemap();

};

#endif