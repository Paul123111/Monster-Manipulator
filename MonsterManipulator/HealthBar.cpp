#include "HealthBar.h"
#include <iostream>

using namespace sf;

HealthBar::HealthBar(float& health, const float maxHealth, sf::Color colour) : m_Health(health), m_MaxHealth(maxHealth) {
	m_BarLength = (m_MaxHealth < 400) ? m_MaxHealth * 0.5 : 200;
	//std::cout << m_BarLength << ", " << m_MaxHealth << ", " << m_Health << std::endl;
	
	// maxHealthBar
	m_MaxHealthBar.setFillColor(Color::Black);
	m_MaxHealthBar.setPosition(m_Transform.x - 160, m_Transform.y - 220);
	m_MaxHealthBar.setSize(Vector2f((m_BarLength) + 4, 14));

	//// healthbar
	m_HealthBar.setFillColor(colour);
	m_HealthBar.setPosition(m_Transform.x - 150, m_Transform.y - 200);
	m_HealthBar.setSize(Vector2f(((m_Health / m_MaxHealth) * m_BarLength), 10));

}

void HealthBar::render(sf::RenderWindow& window) {
	window.draw(m_MaxHealthBar);
	window.draw(m_HealthBar);
}

void HealthBar::update(const ColliderComponent& collider) {
	m_Transform = collider.getCollider()->getPosition();

	// maxHealthBar
	m_MaxHealthBar.setPosition(m_Transform.x - (m_BarLength/2)-2, m_Transform.y - collider.getCollider()->getGlobalBounds().height / 2 - 27);

	// healthbar
	m_HealthBar.setSize(Vector2f(((m_Health / m_MaxHealth) * m_BarLength), 10));
	m_HealthBar.setPosition(m_Transform.x - m_BarLength/2, m_Transform.y - collider.getCollider()->getGlobalBounds().height / 2 - 25);
	
}

void HealthBar::updateBarLength() {
	m_BarLength = (m_MaxHealth < 3000) ? m_MaxHealth * 0.5 : 1500;
	m_MaxHealthBar.setSize(Vector2f(((m_Health / m_MaxHealth) * m_BarLength) + 4, 14));
}