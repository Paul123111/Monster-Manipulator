#include "EnemySpawner.h"
#include "../attacks/Projectile.h"

// modified from zombieArena
Enemy* EnemySpawner::createWave(int numAliens, IntRect arena)
{
    Enemy* aliens = new Enemy[numAliens];

    int maxX = arena.left + arena.width - 20;
    int minX = arena.left + 20;

    srand((int)time(0));
    for (int i = 0; i < numAliens; i++)
    {
        // Which side should the zombie spawn
        int side = (rand() % 2);
        float x = 0, y = 0;

        switch (side)
        {
        case 0:
            // left
            x = minX;
            y = 400;
            break;

        case 1:
            // right
            x = maxX;
            y = 400;
            break;
        }

        // Bloater, crawler or runner
        int type = (rand() % 3);

        // Spawn the new zombie into the array
        aliens[i].spawn(x, y, type, i);

    }
    return aliens;
}