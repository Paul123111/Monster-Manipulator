//--------------------------------------------------------
//    **** MonsterManipulator.cpp - Main Function ****
//--------------------------------------------------------

#include "src/engine/Engine.h"
#include <SFML/Audio.hpp>

using namespace sf;

int main()
{
    // Declare an instance of engine
    Engine engine;

    // Game loop
    engine.run();

    // Quit in the usual way
    return 0;
}


/*

    TODO finish this plan and actually do some work on the game

    TODO graphics - DONE
    TODO animations - DONE
    TODO melee attack - just large projectile - DONE
    TODO camera - DONE
    TODO wave system
    TODO shapeshifting
    TODO fire rate pickup - scrapped
    TODO HUD
    TODO more enemies
    TODO projectile collision


    State Machine for Actor:
    Give actor a finite state machine(s) that allow an actor to:
    - MoveState
    - AttackState

    

    Basic Architecture Plan:

    - Entity.cpp 
        - for basic player and enemy movement and properties (hp etc.),
        - planning to abstract this 
        because I think it would be easier to have enemies 
        have the same movement logic as player character due to possessing enemies
        - unique elements of both will be in different classes
    
    - PlayableCharacter.cpp - inherits entity
        - for controlling whatever is player

    - Player - inherits PlayabldeCharacter
        - might be too abstract
    
    - PlayableEnemy - inherits PlayableCharacter
        - might be too abstract
    
    - Enemies

    - Attack interface
        - aim() - for aiming appearance after being used
        - attack() - for attacking - need parameters for this

    - Arena - to be planned


    ---- Component System
    - Entity - gameobject that has vector of components
    - Component - does something - eg sprite component

    - SpriteComponent - Sprite + Texture
    - Transform - Position, optionally Rotation, Scale
    - InputComponent 

*/