// Credits - heavily modified version of player from Zombie-Arena

#include "Player.h"
#include "Actor.h"
#include <vector>
#include <math.h> /* atan2 */
#include "../holders/TextureHolder.h"
#include "../gameobjects/Ground.h"
#include <iostream>
#include "../attacks/RangedAttack.h"
#include <SFML/Graphics.hpp>

//Player::Player(const RangedAttack& rangedAttack) : Actor(600, 1200, "graphics/RobotSpritesheet.png", { 0, 0, 14, 29 }, 500, 600, ColliderComponent::Tag::robot, rangedAttack), jumpSound("sound/Jump.wav") {
//
//	m_UpPressed = false;
//	m_DownPressed = false;
//	m_LeftPressed = false;
//	m_RightPressed = false;
//}


// pointer
Player::Player() : Actor(ActorStats(250, 250, 1000, 1500, 3, 0, 1000, 2000, 1, true, 3, "graphics/RobotSpritesheet.png", "graphics/Bullet.png", { 0, 0, 14, 29 }, "sound/ShapeshiftGun.wav"), 2500, 800, ColliderComponent::Tag::robot,
	sf::Color::Red), jumpSound("sound/Jump.wav") {
	m_UpPressed = false;
	m_DownPressed = false;
	m_LeftPressed = false;
	m_RightPressed = false;
}

void Player::lookAtMouse(sf::Vector2f mouseCoords) {
	if (mouseCoords.x > getCenter().x) {
		lookRight();
	} else {
		lookLeft();
	}
}

void Player::unshift() {
	if (m_Stats.getPlayerTexture() == "graphics/RobotSpritesheet.png") return;
	ColliderComponent& collider = getColliderComponent();
	shift(ActorStats(250, 250, 1000/2, 1500, 3, 0, 1000, 2000/2, 0.5f, true, 3, "graphics/RobotSpritesheet.png", "graphics/Bullet.png", { 0, 0, 14, 29 }, "sound/ShapeshiftGun.wav"), collider);
}

void Player::resetStats() {
	m_Health = 250;
	getStats().setAlive(true);
	ColliderComponent& collider = getColliderComponent();
	shift(ActorStats(250, 250, 1000 / 2, 1500, 3, 0, 1000, 2000 / 2, 0.5f, true, 3, "graphics/RobotSpritesheet.png", "graphics/Bullet.png", { 0, 0, 14, 29 }, "sound/ShapeshiftGun.wav"), collider);
	m_Position.x = 2500;
	m_Position.y = 800;
}

//Sprite Player::getSprite() {
//	return m_Sprite;
//}

void Player::wPressed() {
	if (m_Grounded) {
		jumpSound.play();
	}

	jump();
}

void Player::aPressed() {
	moveLeft();
}

void Player::sPressed() {
	dropPlatform();
}

void Player::dPressed() {
	moveRight();
}

void Player::wReleased() {
	cutJump();
}

void Player::aReleased() {
	stopLeft();
}

void Player::sReleased() {
	stopDrop();
}

void Player::dReleased() {
	stopRight();
}

void Player::shoot(sf::Vector2f mouseCoords, const Time& gameTimeTotal) {
	getAttack()->attack(getCenter(), mouseCoords, gameTimeTotal);
}

//Player::~Player() {
//
//}
