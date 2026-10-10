#ifndef RangedAttack_h
#define RangedAttack_h

#include "IAttack.h"
#include "Projectile.h"
#include <SFML/Graphics.hpp>
#include "../components/AudioComponent.h"
#include <string>

class RangedAttack : public IAttack {
private:
	//const int DAMAGE;
	float& m_FireRate;
	Projectile* m_Projectiles[20];
	const float NUM_PROJECTILES = 20;

	int m_CurrentBullet = 0;
	Time m_LastFired;

	AudioComponent* m_AttackSound;

public:
	~RangedAttack();
	RangedAttack(int damage, float range, float bulletSpeed, float& fireRate, std::string audioFilename, std::string bulletFilename, bool shiftProjectile, float scale);
	RangedAttack(const RangedAttack& rangedAttack);
	virtual void attack(sf::Vector2f entityCoords, sf::Vector2f targetCoords, const Time& gameTimeTotal);

	// for enemies, only attack when in range
	//bool inRange(sf::Vector2f entityCoords, sf::Vector2f targetPos);
	
	void render(sf::RenderWindow& window);
	void update(float elapsedTime, ColliderComponent* hitboxes, ColliderComponent::Tag tag, ActorStats* actorStats, int numEntities, int& score);
	
	void modify(int damage, float range, float bulletSpeed, std::string audioFilename, std::string bulletFilename, bool shiftProjectile, float scale);

	// getters
	//const float getRange();
	//const float getEnemyRange();
	float getFireRate();
	AudioComponent* getAudio() const;
	//AudioComponent getAudioComponent();
	const Texture& getTexture();
	//Projectile** getProjectiles();
};

#endif