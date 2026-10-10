#ifndef HealthBar_h
#define HealthBar_h

#include <SFML/Graphics.hpp>
#include "../components/UIComponent.h"
#include "../components/ColliderComponent.h"

class HealthBar : public UIComponent
{
private:
	// UI for the healthbar
	sf::RectangleShape m_HealthBar;
	sf::RectangleShape m_MaxHealthBar;
	//sf::Text text;

	float& m_Health;
	const float m_MaxHealth;
	int m_BarLength;

public:
	HealthBar(float& health, const float maxHealth, sf::Color colour);
	virtual void render(sf::RenderWindow& window);
	// called every frame
	void update(const ColliderComponent& collider);
	// only called when needed
	void updateBarLength();

};

#endif