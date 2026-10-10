#ifndef Actor_h
#define Actor_h

#include <SFML/Graphics.hpp>
#include "../gameobjects/Ground.h"
#include <string>
#include "../components/ColliderComponent.h"
#include "../attacks/RangedAttack.h"
#include "../gameobjects/HealthBar.h"
#include "../engine/IDrawable.h"
#include "../observer/Subject.h"
#include "ActorStats.h"

// An actor is an object affected by physics with the ability to move


class Actor /*: public IDrawable*/
{
private:
	// actor stats
	const float GRAVITY = 2000.0f;
	const float TERMINAL_VELOCITY = 1500.0f;
	float m_FallSpeed = 0.0f;
	const float FAST_FALL_SPEED = 4000.0f;

	Time m_lastAnimation;

	ColliderComponent m_ColliderComponent;

	/*const sf::IntRect PLAYER_BOUNDS = { 100, 100, 1900, 620 };*/

	// Check if entity is grounded
	void grounded(std::vector<Ground> platforms);

	RangedAttack* m_RangedAttack;

protected:

	ActorStats m_Stats;
	
	// references to stats
	float& m_Health;
	//float& MAX_HEALTH;
	float& m_Speed;
	float& m_JumpSpeed;
	float& m_Scale;

	bool m_Grounded = false;

	// Player sprite
	Sprite m_Sprite;

	// Player texture
	Texture m_Texture;
	IntRect& m_TextureRect;

	sf::Vector2f m_Position;

	HealthBar* m_HealthBar;

	// deciding when to move
	bool m_MovingUp = false;
	bool m_MovingDown = false;
	bool m_MovingLeft = false;
	bool m_MovingRight = false;

	// Move the actor
	void moveLeft();
	void moveRight();

	void jump();
	void cutJump();

	void dropPlatform();
	void stopDrop();

	// Stop the actor moving in a specific direction
	void stopLeft();
	void stopRight();

	// Look in a direction
	void lookLeft();
	void lookRight();

public:
	Actor(const ActorStats actorStats, int startX, int startY, ColliderComponent::Tag tag,
		sf::Color healthColour);
	virtual ~Actor() { delete m_RangedAttack; delete m_HealthBar; };

	// Called every frame
	void update(float elapsedTime, std::vector<Ground> platforms, const sf::IntRect& bounds);

	// Where is the player?
	FloatRect getPosition();

	RangedAttack* getAttack();

	// Where is the centre of the player?
	Vector2f getCenter();

	Sprite getSprite();

	ColliderComponent& getColliderComponent();

	const float getSpeed();
	const float getJumpSpeed();
	const Texture& getTexture();

	// Animate actor by cycling through textures until new 
	void animate(const Time& gameTimeTotal, float millisecondsNextFrame);

	void shift(const ActorStats actorStats, const ColliderComponent& collider);

	//float getScale();

	virtual void render(sf::RenderWindow& window);
	
	ActorStats& getStats();
};

#endif