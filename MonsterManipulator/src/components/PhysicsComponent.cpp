#include "PhysicsComponent.h"
//unused
void PhysicsComponent::grounded(std::vector<Ground> platforms) {
	// check if player is grounded
	if (m_FallSpeed > 0) {
		for (auto iter = platforms.begin(); iter < platforms.end(); ++iter) {
			if (iter->getIntRect().intersects(collider) && collider.getPosition().y < iter->getIntRect().top + 5) {
				m_Grounded = true;
				m_Position.y = iter->getIntRect().top;
				m_FallSpeed = 0;
			}
		}
	}
	else {
		m_Grounded = false;
	}
}