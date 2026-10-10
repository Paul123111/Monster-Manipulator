#ifndef UIComponent_h
#define UIComponent_h

#include <SFML/Graphics.hpp>
#include "../engine/IDrawable.h"

// a component to be used in UI objects
class UIComponent : public IDrawable
{
protected:
	sf::Vector2f m_Transform;
	const sf::Vector2f m_Resolution;

public:
	UIComponent();
	UIComponent(float transformX, float transformY);
	virtual void render(sf::RenderWindow& window) = 0;
	
	// getters and setters
	sf::Vector2f getTransform();
	void setTransform(sf::Vector2f transform);
	void setTransform(float transformX, float transformY);

};

#endif