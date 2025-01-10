#include "Enemy.h"
#include <math.h>
#include <iostream>

Enemy::Enemy(ActorStats actorStats, float enemyRange, int startX, int startY, ColliderComponent::Tag tag) :
	Actor(actorStats, startX, startY, tag, sf::Color::Green), ENEMY_RANGE(enemyRange)
{
	//m_RangedAttack = new RangedAttack(100, 400, 300, 300, 2, "sound/LaserGun.wav", "graphics/AlienBullet.png");
	//m_Sprite.setScale(3, 3);
	//m_Sprite.setOrigin(6, 10);
}

Enemy::Enemy() : 
	Actor(ActorStats(), 100, 100, ColliderComponent::Tag::alienRanger, sf::Color::Green), ENEMY_RANGE(100 + (rand() % 100)) {}

bool Enemy::inRange(sf::Vector2f targetPos) {
	return (std::abs(getCenter().x - targetPos.x) < ENEMY_RANGE);
}

void Enemy::spawn(float startX, float startY, int type, int seed) {
	srand((int) time(0) + seed);
	switch (type) {
	case 0: { // big green
		float health = 1000 + (rand() % 1000);
		ActorStats actorStats = ActorStats(health, health, 20 + (rand() % 50), 700 + (rand() % 200), 6 + (rand() % 4), 5, 2000, 300 + (rand() % 200), 2, false, 5 + (rand() % 10), "graphics/AlienSpritesheet.png", "graphics/AlienBullet.png", {0, 0, 16, 27}, "sound/LaserGun.wav");
		shift(actorStats, getColliderComponent());
		ENEMY_RANGE = 1000 + (rand() & 200);
		m_Position.x = startX;
		m_Position.y = startY;
		break;
	}
	case 1: { // big red
		float health = 100 + (rand() % 1000);
		ActorStats actorStats = ActorStats(health, health, 100 + (rand() % 50), 1000 + (rand() % 200), 6 + (rand() % 4), 1 + (rand() % 3), 2000, 500 + (rand() % 100), 1, false, 3, "graphics/RedAlienSpritesheet.png", "graphics/Bullet.png", { 0, 0, 16, 27 }, "sound/LaserGun.wav");
		shift(actorStats, getColliderComponent());
		ENEMY_RANGE = 600 + (rand() & 200);
		break;
	}
	case 2: { // small green
		float health = 1000 + (rand() % 1000);
		ActorStats actorStats = ActorStats(health, health, 240 + (rand() % 50), 700 + (rand() % 200), 1 + (rand() % 4), 2, 2000, 600 + (rand() % 200), 0.5f, false, 5 + (rand() % 10), "graphics/AlienSpritesheet.png", "graphics/AlienBullet.png", { 0, 0, 16, 27 }, "sound/LaserGun.wav");
		shift(actorStats, getColliderComponent());
		ENEMY_RANGE = 500 + (rand() & 200);
		break;
	}
	}

}

void Enemy::update(float elapsedTime, std::vector<Ground> platforms, Player& player, const sf::IntRect& bounds, const Time& gameTimeTotal) {

	if (!(m_Stats.isAlive())) return;
	//std::cout << getColliderComponent().isAlive();

	Actor::update(elapsedTime, platforms, bounds);

	// look at player
	if (player.getCenter().x <= getCenter().x) {
		lookLeft();
	}
	else {
		lookRight();
	}

	// move in player's direction
	if (inRange(player.getCenter())) {
		stopLeft();
		stopRight();
		getAttack()->attack(getCenter(), player.getCenter(), gameTimeTotal);
    } else if (player.getCenter().x <= getCenter().x) {
		stopRight();
		moveLeft();
		//lookLeft();
	} else {
		stopLeft();
		moveRight();
		//lookRight();
	}

	// jump if player if higher than enemy
	if (player.getCenter().y < getCenter().y - 400) {
		jump();
	}
	else if (player.getCenter().y > getCenter().y + 100) {
		cutJump();
	}

	//drop if player is lower
	if (player.getCenter().y > getCenter().y+100) {
		dropPlatform();
	}
	else {
		stopDrop();
	}
}