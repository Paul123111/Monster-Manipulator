#ifndef PlayerHolder_h
#define PlayerHolder_h

#include "../entities/Player.h"

class PlayerHolder
{
private:
	static PlayerHolder* m_s_Instance;
	Player m_Player = Player();

public:
	PlayerHolder();
	static Player& getPlayer();

};

#endif