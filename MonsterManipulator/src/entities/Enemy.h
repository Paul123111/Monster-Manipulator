#ifndef Enemy_h
#define Enemy_h

#include "Actor.h"
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "../attacks/RangedAttack.h"

class Enemy : public Actor {

private:
	float ENEMY_RANGE;

public:
	Enemy(ActorStats actorStats, float enemyRange, int startX, int startY, ColliderComponent::Tag tag);
	Enemy(); // create a random enemy
	//virtual ~Enemy() { delete m_RangedAttack;  };
	bool inRange(sf::Vector2f targetPos);
	void spawn(float startX, float startY, int type, int seed);

	// Called every frame
	void update(float elapsedTime, std::vector<Ground> platforms, Player& player, const sf::IntRect& bounds, const Time& gameTimeTotal);

};

#endif

