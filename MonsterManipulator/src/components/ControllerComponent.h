#ifndef ControllerComponent_h
#define ControllerComponent_h

#include <vector>
#include "../gameobjects/Ground.h"

//unused
class ControllerComponent
{
private:

public:
	// Move the entity left/right
	void moveLeft();
	void moveRight();
	// Stop the player moving in a specific direction
	void stopLeft();
	void stopRight();

	// Entity can jump
	void jump();
	void cutJump();

	// Entity can drop through platform
	void dropPlatform();
	void stopDrop();

	// Check if player is grounded
	void grounded(std::vector<Ground> platforms);

	// Called every frame
	void update(float elapsedTime, std::vector<Ground> platforms);

};

#endif