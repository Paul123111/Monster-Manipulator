#ifndef IAttack_h
#define IAttack_h

#include <SFML/Graphics.hpp>

class IAttack {
private:

public:
	virtual void attack(sf::Vector2f entityCoords, sf::Vector2f targetCoords, const sf::Time& gameTimeTotal) = 0;

};

#endif