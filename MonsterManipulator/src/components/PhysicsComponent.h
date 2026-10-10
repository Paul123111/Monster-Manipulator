#ifndef PhysicsComponent_h
#define PhysicsComponent_h

#include <vector>
#include "../gameobjects/Ground.h"

// to factor out circular dependencies between actors and projectile
class PhysicsComponent
{
private:
	bool m_Grounded = false;
	const float GRAVITY = 2000.0f;
	const float TERMINAL_VELOCITY = 1500.0f;
	float m_FallSpeed = 0.0f;
	
	FloatRect collider;
	Vector2f m_Position;

	// Check if entity is grounded
	void grounded(std::vector<Ground> platforms);


public:
	// Called every frame
	//void update(float elapsedTime, std::vector<Ground> platforms);
	//bool isGrounded();

};

#endif

