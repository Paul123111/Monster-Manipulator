#include "ActorStats.h"
#include "../holders/TextureHolder.h"

void ActorStats::onNotify(const int num) {
	m_Alive = hit(num);
}

// fills out stats for actors - avoids circular dependencies with projectile.h - would probably be reworked 
ActorStats::ActorStats(float health, float maxHealth, float speed, float jump, float scale, int damage, float range, float bulletSpeed, float fireRate, 
	bool shiftProjectile, float bulletScale, std::string playerTexture, std::string bulletTexture, sf::IntRect textureRect, std::string attackSound) :
	m_Health(health), MAX_HEALTH(maxHealth), m_Speed(speed), m_JumpSpeed(jump), m_Scale(scale), m_Damage(damage), m_Range(range), m_BulletSpeed(bulletSpeed), 
	m_FireRate(fireRate), m_ShiftProjectile(shiftProjectile), m_BulletScale(bulletScale), m_PlayerTexture(playerTexture), m_BulletTexture(bulletTexture), 
	m_TextureRect(textureRect), m_AttackSound(attackSound) {}

ActorStats::ActorStats() :
	m_Health(100), MAX_HEALTH(100), m_Speed(100), m_JumpSpeed(100), m_Scale(1), m_Damage(100), m_Range(100), m_BulletSpeed(100),
	m_FireRate(10), m_ShiftProjectile(false), m_BulletScale(3), m_PlayerTexture("graphics/RobotSpritesheet.png"), m_BulletTexture("graphics/AlienBullet.png"), 
	m_TextureRect({0, 0, 1, 1}), m_AttackSound("sound/LaserGun.wav") {}

ActorStats::ActorStats(const ActorStats& actorStats) : 
	m_Health(actorStats.m_Health), MAX_HEALTH(actorStats.MAX_HEALTH), m_Speed(actorStats.m_Speed), m_JumpSpeed(actorStats.m_JumpSpeed), 
	m_Scale(actorStats.m_Scale), m_Damage(actorStats.m_Damage), m_Range(actorStats.m_Range), m_BulletSpeed(actorStats.m_BulletSpeed),
	m_FireRate(actorStats.m_FireRate), m_ShiftProjectile(actorStats.m_ShiftProjectile), m_BulletScale(actorStats.m_BulletScale),
	m_PlayerTexture(actorStats.m_PlayerTexture), m_BulletTexture(actorStats.m_BulletTexture), m_TextureRect(actorStats.m_TextureRect), m_AttackSound(actorStats.m_AttackSound) {}

void ActorStats::modify(const ActorStats& actorStats, float damageMultipler, float fireRateMultiplier, float bulletSpeedMultiplier) {
	//m_Health = actorStats.m_Health;
	//MAX_HEALTH = actorStats.MAX_HEALTH;
	m_Speed = actorStats.m_Speed * fireRateMultiplier;
	m_JumpSpeed = actorStats.m_JumpSpeed;
	m_Scale = actorStats.m_Scale;

	m_Damage = actorStats.m_Damage * damageMultipler;
	m_Range = actorStats.m_Range;
	m_BulletSpeed = actorStats.m_BulletSpeed * bulletSpeedMultiplier;
	m_FireRate = actorStats.m_FireRate * fireRateMultiplier;
	m_ShiftProjectile = actorStats.m_ShiftProjectile;
	m_BulletScale = actorStats.m_BulletScale;

	m_PlayerTexture = actorStats.m_PlayerTexture;
	m_BulletTexture = actorStats.m_BulletTexture;
	m_TextureRect = actorStats.m_TextureRect;

	m_AttackSound = actorStats.m_AttackSound;
}

void ActorStats::modifyHealth(const ActorStats& actorStats) {
	m_Health = actorStats.m_Health;
	MAX_HEALTH = actorStats.MAX_HEALTH;
}

void ActorStats::setSound(std::string filename) {
	m_AttackSound = filename;
}

float& ActorStats::getHealthRef() {
	return m_Health;
}

float& ActorStats::getMaxHealth() {
	return MAX_HEALTH;
}

float& ActorStats::getSpeedRef() {
	return m_Speed;
}

float& ActorStats::getJumpSpeedRef() {
	return m_JumpSpeed;
}

float& ActorStats::getScaleRef() {
	return m_Scale;
}

int ActorStats::getDamage() {
	return m_Damage;
}

float ActorStats::getRange() {
	return m_Range;
}

float ActorStats::getBulletSpeed() {
	return m_BulletSpeed;
}

float& ActorStats::getFireRateRef() {
	return m_FireRate;
}

bool ActorStats::isShiftProjectile() {
	return m_ShiftProjectile;
}

float ActorStats::getBulletScale() {
	return m_BulletScale;
}

bool ActorStats::hit(int damage) {
	m_Health -= damage;

	if (m_Health <= 0) {
		m_Health = 0;
		return false; // not alive
	}
	else if (m_Health > MAX_HEALTH) {
		m_Health = MAX_HEALTH;
	}

	return true; // alive
}

bool ActorStats::isAlive() {
	return m_Alive;
}

void ActorStats::setAlive(bool alive) {
	m_Alive = alive;
}

std::string ActorStats::getPlayerTexture() {
	return m_PlayerTexture;
}

std::string ActorStats::getBulletTexture() {
	return m_BulletTexture;
}

sf::IntRect& ActorStats::getTextureRectRef() {
	return m_TextureRect;
}

std::string ActorStats::getAttackSound() const {
	return m_AttackSound;
}