#include "Actor.h"
#include <vector>
#include <string>
#include "../holders/TextureHolder.h"
#include "../gameobjects/Ground.h"
#include <memory>

Actor::Actor(const ActorStats actorStats, int startX, int startY, ColliderComponent::Tag tag,
	Color colour) :
	//m_Stats(actorStats),
	m_Speed(m_Stats.getSpeedRef()), m_JumpSpeed(m_Stats.getJumpSpeedRef()), 
	m_RangedAttack(new RangedAttack(m_Stats.getDamage(), m_Stats.getRange(), m_Stats.getBulletSpeed(), m_Stats.getFireRateRef(),
		"sound/LaserGun.wav", "graphics/Bullet.png", m_Stats.isShiftProjectile(), m_Stats.getBulletScale())), m_Scale(m_Stats.getScaleRef()), m_Health(m_Stats.getHealthRef()),
	m_ColliderComponent(new RectangleShape(Vector2f(8, 25)), tag), m_TextureRect(m_Stats.getTextureRectRef()) {

	m_Stats.modifyHealth(actorStats);
	m_Stats.modify(actorStats, 1, 1, 1);

	// Associate a texture with the sprite
	//m_Texture.loadFromFile("graphics/PrototypeTiles.png", { 96, 96, 32, 32 });
	m_Texture = TextureHolder::GetTexture(m_Stats.getPlayerTexture());
	m_Sprite.setTexture(m_Texture);
	m_Sprite.setTextureRect(m_TextureRect);
	m_ColliderComponent.getCollider()->setOrigin(m_ColliderComponent.getCollider()->getGlobalBounds().width/2, m_ColliderComponent.getCollider()->getGlobalBounds().height / 2.5f);
	m_ColliderComponent.getCollider()->setScale(m_Scale, m_Scale);
	
	// Set the origin of the sprite to the centre for smooth rotation
	m_Sprite.setOrigin(m_TextureRect.width / 3, m_TextureRect.height / 2);
	m_Sprite.setScale(m_Scale, m_Scale);

	m_Position.x = startX;
	m_Position.y = startY;

	//std::cout << &m_Health;

	m_HealthBar = new HealthBar(m_Health, m_Stats.getMaxHealth(), colour);

	//std::cout << m_RangedAttack->getFireRate();

	m_ColliderComponent.getSubject()->addObserver(&m_Stats);

	m_RangedAttack->modify(m_Stats.getDamage(), m_Stats.getRange(), m_Stats.getBulletSpeed(),
		m_Stats.getAttackSound(), m_Stats.getBulletTexture(), m_Stats.isShiftProjectile(), m_Stats.getBulletScale());

	//std::cout << m_Health << std::endl;
}

FloatRect Actor::getPosition() {
	return m_Sprite.getGlobalBounds();
}

Vector2f Actor::getCenter() {
	return m_Position;
}

ColliderComponent& Actor::getColliderComponent() {
	return m_ColliderComponent;
}

Sprite Actor::getSprite() {
	return m_Sprite;
}

void Actor::lookLeft() {
	m_Sprite.setScale(-m_Scale, m_Scale);
	m_ColliderComponent.getCollider()->setScale(-m_Scale, m_Scale);
}

void Actor::lookRight() {
	m_Sprite.setScale(m_Scale, m_Scale);
	m_ColliderComponent.getCollider()->setScale(m_Scale, m_Scale);
}

void Actor::grounded(std::vector<Ground> platforms) {
	// check if Actor lands while falling
	if (m_FallSpeed >= 0) {
		for (auto iter = platforms.begin(); iter < platforms.end(); ++iter) {
			if (iter->getIntRect().intersects(m_ColliderComponent.getCollider()->getGlobalBounds()) && (!iter->getDroppable() || m_ColliderComponent.getCollider()->getGlobalBounds().top + m_ColliderComponent.getCollider()->getGlobalBounds().height < iter->getIntRect().top + 32) && (!m_MovingDown || !iter->getDroppable())) {
				m_Grounded = true;
				m_Position.y = iter->getIntRect().top - 3*(m_ColliderComponent.getCollider()->getGlobalBounds().height / 5) + 1;
				m_FallSpeed = 0;
				return;
			}
		}
		m_Grounded = false;
	}
	else {
		m_Grounded = false;
	}
}

void Actor::animate(const Time& gameTimeTotal, float millisecondsNextFrame) {
	if ((gameTimeTotal.asMilliseconds() - m_lastAnimation.asMilliseconds()) > millisecondsNextFrame) {
		if (m_TextureRect.left >= m_Texture.getSize().x-16) {
			m_TextureRect.left = 0;
		}
		else {
			m_TextureRect.left += 16;
		}

		//std::cout << m_TextureRect.left;
		m_lastAnimation = gameTimeTotal;
		m_Sprite.setTextureRect(m_TextureRect);
	}

}

void Actor::update(float elapsedTime, std::vector<Ground> platforms, const sf::IntRect& bounds) {

	if (!m_Stats.isAlive()) return;
	FloatRect rect = m_Sprite.getGlobalBounds();
	m_ColliderComponent.getCollider()->setPosition(getCenter());

	grounded(platforms);

	// Actor falls unless grounded
	if (!m_Grounded) {
		// acceleration due to gravity
		if (m_FallSpeed < TERMINAL_VELOCITY) {
			m_FallSpeed += GRAVITY * elapsedTime;
		}
		else if (m_FallSpeed > TERMINAL_VELOCITY) {
			m_FallSpeed = TERMINAL_VELOCITY;
		}

		m_Position.y += m_FallSpeed * elapsedTime;

	}

	if (m_MovingRight) {
		m_Position.x += m_Speed * elapsedTime;
	}

	if (m_MovingLeft) {
		m_Position.x -= m_Speed * elapsedTime;
	}

	// horizontal bounds
	if (m_Position.x > bounds.left + bounds.width) {
		m_Position.x = bounds.left + bounds.width;
	}
	else if (m_Position.x < bounds.left+ 20) {
		m_Position.x = bounds.left + 20;
	}

	grounded(platforms);

	if (!m_Grounded && m_MovingDown) {
		m_FallSpeed += FAST_FALL_SPEED * elapsedTime;
	}

	m_Sprite.setPosition(m_Position);

	m_HealthBar->update(m_ColliderComponent);

}

void Actor::moveLeft() {
	m_MovingLeft = true;
}
	
void Actor::moveRight() {
	m_MovingRight = true;
}
	
void Actor::jump() {
	if (m_Grounded) {
		m_Position.y -= 1;
		m_FallSpeed = -m_JumpSpeed;
	}
}
	
void Actor::cutJump() {
	if (m_MovingUp) {
		if (m_FallSpeed < -200) {
			m_FallSpeed = -200;
		}
		m_MovingUp = false;
	}
}
	
void Actor::stopLeft() {
	m_MovingLeft = false;
}
	
void Actor::stopRight() {
	m_MovingRight = false;
}
	
void Actor::dropPlatform() {
	m_MovingDown = true;
	if (m_Grounded && m_Position.y < 850) m_Position.y += 20;
}
	
void Actor::stopDrop() {
	m_MovingDown = false;
}

const float Actor::getSpeed() {
	return m_Speed;
}

const float Actor::getJumpSpeed() {
	return m_JumpSpeed;
}

const Texture& Actor::getTexture() {
	return m_Texture;
}

RangedAttack* Actor::getAttack() {
	return m_RangedAttack;
}

void Actor::shift(const ActorStats actorStats, const ColliderComponent& collider) {

	m_Stats.modify(actorStats, 2, 2, 2);
	if (m_Stats.getAttackSound() == "sound/LaserGun.wav") m_Stats.setSound("sound/PlayerLaserGun.wav");

	m_Texture = TextureHolder::GetTexture(m_Stats.getPlayerTexture());

	m_TextureRect.width = (m_TextureRect.width /** m_Scale*/);
	m_TextureRect.height = (m_TextureRect.height /** m_Scale*/);

	m_Sprite.setOrigin(m_TextureRect.width / 3, m_TextureRect.height / 2);

	//std::cout << textureRect.width << textureRect.height;

	m_Sprite.setTextureRect(m_TextureRect);

	delete m_RangedAttack;
	m_RangedAttack = new RangedAttack(m_Stats.getDamage(), m_Stats.getRange(), m_Stats.getBulletSpeed(), m_Stats.getFireRateRef(),
		m_Stats.getAttackSound(), m_Stats.getBulletTexture(), m_Stats.isShiftProjectile(), m_Stats.getBulletScale());

		//->modify(m_Stats.getDamage(), m_Stats.getRange(), m_Stats.getBulletSpeed(),
		//"sound/LaserGun.wav", "graphics/Bullet.png", false, 10);
	//m_Health = collider.getHealth();
	//MAX_HEALTH = collider.getHealth();
	//m_HealthBar->updateBarLength();
}

void Actor::render(sf::RenderWindow& window) {
	
	m_RangedAttack->render(window);
	if (m_Stats.isAlive()) {
		window.draw(m_Sprite);

		m_HealthBar->render(window);
		//window.draw(*(m_ColliderComponent.getCollider()));
	}
}

ActorStats& Actor::getStats() {
	return m_Stats;
}

//float Actor::getScale() {
//	return m_Scale;
//}
