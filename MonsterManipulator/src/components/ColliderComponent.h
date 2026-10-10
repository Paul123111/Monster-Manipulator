#ifndef ColliderComponent_h
#define ColliderComponent_h

#include "IComponent.h"
#include <SFML/Graphics.hpp>
#include "../observer/Subject.h"
#include <iostream>

// a component that gives gameobjects a hitbox and tag
class ColliderComponent
{
public:
	enum Tag { robot, alienRanger };
	ColliderComponent(sf::RectangleShape* collider, Tag tag/*, float& maxHealth, float& health*/);
	ColliderComponent();
	ColliderComponent(const ColliderComponent& colliderComponent);
	~ColliderComponent() { 
		delete m_Collider;
		//std::cout << &m_Subject;
		delete m_Subject;
	};

	// getters and setters
	sf::RectangleShape* getCollider() const;
	void setCollider(sf::RectangleShape* collider);

	Tag getTag();
	void setTag(Tag tag);

	void hit(float damage); // deduct health (negative for heal) check if entity killed
	/*bool isAlive();
	void setAlive(bool alive);

	float getHealth() const;
	float getMaxHealth() const;*/

	//void setHealthRef();
	//float& setMaxHealthRef();

	Subject* getSubject();

private:
	sf::RectangleShape* m_Collider;
	Tag m_Tag;
	//float& MAX_HEALTH;
	//float& m_Health;
	//bool m_Alive = true;
	Subject* m_Subject = new Subject();

};

#endif