#include "IComponent.h"
#include <SFML/Graphics.hpp>
#include <string>

class SpriteComponent : public IComponent {
public:
	SpriteComponent(std::string filepath) {
		m_Texture.loadFromFile(filepath);
		m_Sprite.setTexture(m_Texture);
	};
	~SpriteComponent() {};

	void Render(sf::RenderWindow& ref) {
		ref.draw(m_Sprite);
	}

private:
	sf::Texture m_Texture;
	sf::Sprite m_Sprite;

};