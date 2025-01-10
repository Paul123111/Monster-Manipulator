#ifndef EnemySpawner_h
#define EnemySpawner_h

#include "Enemy.h"

class EnemySpawner
{
private:

public:
	static Enemy* createWave(int numAliens, IntRect arena);
};

#endif