#include "ColliderComponent.h"
#include <iostream>

ColliderComponent::ColliderComponent(sf::RectangleShape* collider, Tag tag) {
	m_Collider = collider;
	m_Tag = tag;
}

// damaging hitbox has collided with collider
void ColliderComponent::hit(float damage) {
	m_Subject->notify(damage);
}

ColliderComponent::ColliderComponent(const ColliderComponent& colliderComponent) {
	m_Collider = new sf::RectangleShape(*(colliderComponent.getCollider()));
	m_Tag = colliderComponent.m_Tag;
}

//ColliderComponent::~ColliderComponent() {
//	//delete m_Subject;
//	delete m_Collider;
//}

ColliderComponent::ColliderComponent() : m_Collider(new sf::RectangleShape(sf::Vector2f(1, 1))) {
	m_Tag = ColliderComponent::Tag::robot;
}

sf::RectangleShape* ColliderComponent::getCollider() const {
	return m_Collider;
}


void ColliderComponent::setCollider(sf::RectangleShape* collider) {
	delete m_Collider;
	m_Collider = collider;
}

ColliderComponent::Tag ColliderComponent::getTag() {
	return m_Tag;
}

void ColliderComponent::setTag(ColliderComponent::Tag tag) {
	m_Tag = tag;
}

//bool ColliderComponent::isAlive() {
//	return m_Alive;
//}
//
//void ColliderComponent::setAlive(bool alive) {
//	m_Alive = alive;
//}
//
//float ColliderComponent::getHealth() const {
//	return m_Health;
//}
//
//float ColliderComponent::getMaxHealth() const {
//	return MAX_HEALTH;
//}
//
//float& ColliderComponent::getHealthRef() {
//	return m_Health;
//}
//
//float& ColliderComponent::getMaxHealthRef() {
//	return MAX_HEALTH;
//}

Subject* ColliderComponent::getSubject() {
	return m_Subject;
}