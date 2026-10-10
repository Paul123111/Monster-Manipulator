#ifndef ActorStats_h
#define ActorStats_h

#include "../observer/IObserver.h"
#include <SFML/Graphics.hpp>
#include <string>

// actor attributes as references for shapeshifting - not physics
class ActorStats : public IObserver
{
private:

	// actor stats
	float m_Health;
	float MAX_HEALTH;
	float m_Speed;
	float m_JumpSpeed;
	float m_Scale;

	// attack stats
	int m_Damage;
	float m_Range;
	float m_FireRate;
	float m_BulletSpeed;
	bool m_ShiftProjectile = false;
	float m_BulletScale;

	// Texture stats
	std::string m_PlayerTexture;
	std::string m_BulletTexture;
	sf::IntRect m_TextureRect;

	// audio
	std::string m_AttackSound;

	bool m_Alive = true;

public:
	ActorStats(float health, float maxHealth, float speed, float jump, float scale, int damage, float range, float bulletSpeed, float fireRate,
		bool shiftProjectile, float bulletScale, std::string playerTexture, std::string bulletTexture, sf::IntRect textureRect, std::string attackSound);
	ActorStats();
	ActorStats(const ActorStats& actorStats);
	virtual void onNotify(const int num);

	void modify(const ActorStats& actorStats, float damageMultipler, float fireRateMultiplier, float bulletSpeedMultiplier);
	void modifyHealth(const ActorStats& actorStats);

	// getters for references
	float& getHealthRef();
	float& getMaxHealth();
	float& getSpeedRef();
	float& getJumpSpeedRef();
	float& getScaleRef();

	int getDamage();
	float getRange();
	float getBulletSpeed();
	float& getFireRateRef();
	float getBulletScale();
	bool isShiftProjectile();

	std::string getPlayerTexture();
	std::string getBulletTexture();

	sf::IntRect& getTextureRectRef();

	std::string getAttackSound() const;
	void setSound(std::string filename);

	bool isAlive();
	void setAlive(bool alive);

	// health manipulators
	bool hit(int damage); // check if killed

};

#endif