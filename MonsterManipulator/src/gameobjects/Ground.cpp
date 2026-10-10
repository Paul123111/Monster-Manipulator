#include "Ground.h"
#include "../holders/TextureHolder.h"

using namespace sf;

Ground::Ground(IntRect position, Texture& texture, bool droppable) : m_Droppable(droppable), m_IntRect(position), m_tilemap(64, 1, 1, texture) {
	//m_Texture.loadFromFile("graphics/PrototypeTiles.png", { 0, 96, 32, 32 });
	//m_Sprite.setTexture(texture);

	// fill intRect
	//m_Sprite.setScale(position.width/32.0f, position.height/32.0f);
	//m_Sprite.setPosition(position.left, position.top);
	//m_tilemap = TilemapComponent("graphics/Background4.png");
	m_tilemap.createBackground(m_IntRect);

}

const FloatRect Ground::getIntRect() {
	return (FloatRect) m_IntRect;
}

TilemapComponent& Ground::getTilemap() {
	return m_tilemap;
}

const bool Ground::getDroppable() {
	return m_Droppable;
}
