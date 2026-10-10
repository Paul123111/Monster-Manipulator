#ifndef Player_h
#define Player_h

#include <SFML/Graphics.hpp>
#include "../gameobjects/Ground.h"
#include "Actor.h"
#include <map>
#include "../attacks/RangedAttack.h"

using namespace sf;

class Player : public Actor {
private:
	const float START_SPEED = 600;
	const float START_JUMP = 1200;

	// Which directions is the player currently inputting?
	bool m_UpPressed;
	bool m_DownPressed;
	bool m_LeftPressed;
	bool m_RightPressed;

	const float FAST_FALL_SPEED = 4000.0f;

	AudioComponent jumpSound;

	// making new RangedAttacks during runtime is intensive (for shifting), so I keep pointers to alternate attacks for the player
	//std::map<std::string, RangedAttack*> m_AttackMap; // A map holding pairs of String and texture

	//RangedAttack* m_RobotAttack = new RangedAttack(100, 1000, 1000, 1000, 1, "sound/ShapeshiftGun.wav", "graphics/Bullet.png");
	//RangedAttack* m_AlienAttack = new RangedAttack(100, 400, 300, 300, 5, "sound/LaserGun.wav", "graphics/AlienBullet.png");

public:

	void shoot(sf::Vector2f mouseCoords, const Time& gameTimeTotal);
	void lookAtMouse(sf::Vector2f mouseCoords);

	//virtual ~Player() { delete m_RangedAttack; };
	//Player(const RangedAttack& rangedAttack);
	Player();

	//virtual ~Player() override;

	// input functions
	void wPressed();
	void aPressed();
	void sPressed();
	void dPressed();

	void wReleased();
	void aReleased();
	void sReleased();
	void dReleased();

	void unshift();
	void resetStats();

	//RangedAttack* getAttackByName(std::string attackName);

	// Called every frame
	//void update(float elapsedTime, std::vector<Ground> platforms);

};

#endif /* player_hpp */

