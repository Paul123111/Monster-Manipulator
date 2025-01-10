#ifndef IDrawable_h
#define IDrawable_h

#include <SFML/Graphics.hpp>

// objects that can be drawn
class IDrawable
{
public:
	virtual void render(sf::RenderWindow& window) = 0;
};

#endif