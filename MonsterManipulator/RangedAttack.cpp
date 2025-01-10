#include "RangedAttack.h"
#include <iostream>
#include <math.h>
#include <SFML/Graphics.hpp>

RangedAttack::RangedAttack(int damage, float range, float bulletSpeed, float& fireRate, std::string audioFilename, std::string bulletFilename, bool shiftProjectile, float scale) :
	m_FireRate(fireRate), m_AttackSound(new AudioComponent(audioFilename)) {
	//std::cout << audioFilename << std::endl;
	for (int i = 0; i < NUM_PROJECTILES; i++) {
		m_Projectiles[i] = new Projectile(damage, range, bulletSpeed, bulletFilename, shiftProjectile, scale);
	}
}

RangedAttack::RangedAttack(const RangedAttack& rangedAttack) :
	m_FireRate(rangedAttack.m_FireRate), m_AttackSound(rangedAttack.getAudio()) {
	for (int i = 0; i < NUM_PROJECTILES; i++) {
		m_Projectiles[i] = new Projectile(*(rangedAttack.m_Projectiles[0]));
	}
	//std::cout << &rangedAttack.getAudio() << &m_AttackSound << std::endl;
}

void RangedAttack::modify(int damage, float range, float bulletSpeed, std::string audioFilename, std::string bulletFilename, bool shiftProjectile, float scale) {
	//std::cout << audioFilename << std::endl;
	delete m_AttackSound;
	m_AttackSound = new AudioComponent(audioFilename);
	for (int i = 0; i < NUM_PROJECTILES; i++) {
		delete m_Projectiles[i];
		m_Projectiles[i] = new Projectile(damage, range, bulletSpeed, bulletFilename, shiftProjectile, scale);
	}
}

RangedAttack::~RangedAttack() {
	delete m_AttackSound;
	for (int i = 0; i < NUM_PROJECTILES; i++) {
		delete m_Projectiles[i];
	}
}

void RangedAttack::attack(sf::Vector2f entityCoords, sf::Vector2f targetCoords, const Time& gameTimeTotal) {
	if (gameTimeTotal.asMilliseconds() - m_LastFired.asMilliseconds() > 1000.0f / m_FireRate) {
		m_CurrentBullet++;
		if (m_CurrentBullet > NUM_PROJECTILES-1) {
			m_CurrentBullet = 0;
		}
		m_AttackSound->play();
		m_Projectiles[m_CurrentBullet]->shoot(entityCoords.x, entityCoords.y, targetCoords.x, targetCoords.y);
		m_LastFired = gameTimeTotal;
	}
}

//bool RangedAttack::inRange(sf::Vector2f entityCoords, sf::Vector2f targetPos) {
//	return (std::abs(entityCoords.x-targetPos.x) < ENEMY_RANGE);
//}

void RangedAttack::render(sf::RenderWindow& window) {
	for (int i = 0; i < NUM_PROJECTILES; i++) {
		if (m_Projectiles[i]->isInFlight()) {
			m_Projectiles[i]->render(window);
		}
	}
}

void RangedAttack::update(float elapsedTime, ColliderComponent* hitboxes, ColliderComponent::Tag tag, ActorStats* actorStats, int numEntities, int& score) {
	for (int i = 0; i < NUM_PROJECTILES; i++) {
		if (m_Projectiles[i] != nullptr && m_Projectiles[i]->isInFlight()) {
			//std::cout << m_Projectiles[i]->getPosition().top << std::endl;
			m_Projectiles[i]->update(elapsedTime, hitboxes, tag, actorStats, numEntities, score);
		}
	}
}

float RangedAttack::getFireRate() {
	return m_FireRate;
}

const Texture& RangedAttack::getTexture() {
	return m_Projectiles[0]->getTexture();
}

AudioComponent* RangedAttack::getAudio() const {
	return m_AttackSound;
}