//---------------------------------
//    **** HANDLE INPUTS ****
//---------------------------------

// Credits - engine notes from moodle

#include "Engine.h"
#include "../entities/EnemySpawner.h"

using namespace sf;

void Engine::input() {
    // from zombie arena
    Event event;
    while (m_Window.pollEvent(event)) {
        if (event.type == Event::Closed) {
            m_Window.close();
        }
        if (event.type == Event::KeyPressed) {
            // Pause game while playing
            if ((event.key.code == Keyboard::Return || event.key.code == Keyboard::Q) && state == State::PLAYING) {
                state = State::PAUSED;
            }
            // Restart while paused
            else if ((event.key.code == Keyboard::Return || event.key.code == Keyboard::Q) && state == State::PAUSED) {
                state = State::PLAYING;
                // Reset the clock so there isn't a frame jump
                m_Clock.restart();
            }
            else if ((event.key.code == Keyboard::Return || event.key.code == Keyboard::Q) && state == State::GAME_OVER) {
                m_Player.resetStats();
                wave = 1;
                numEnemies = 3;
                delete medkit;
                medkit = new Projectile(-100, 100, 0, "graphics/Medkit.png", false, 10);
                medkit->shoot(200 + (rand() % 3000), 500 + (rand() % 100), 200, 200);
                setActorStats(numEnemies);
                m_Enemies = EnemySpawner::createWave(numEnemies, PLAYER_BOUNDS);
                state = State::PLAYING;
                m_Clock.restart();
            }
            else if ((event.key.code == Keyboard::Return || event.key.code == Keyboard::Q) && state == State::NEXT_WAVE) {
                m_Player.resetStats();
                wave += 1;
                numEnemies += 1;
                delete medkit;
                medkit = new Projectile(-100, 100, 0, "graphics/Medkit.png", false, 10);
                medkit->shoot(200 + (rand() % 3000), 500 + (rand() % 100), 200, 200);
                setActorStats(numEnemies);
                m_Enemies = EnemySpawner::createWave(numEnemies, PLAYER_BOUNDS);
                state = State::PLAYING;
                m_Clock.restart();
            }
            if (state == State::PLAYING && event.key.code == Keyboard::Z) {
                m_Player.unshift();
            }
            if (event.key.code == Keyboard::F11) {
                cycleWindowMode();
            }
        } // end if event.type == keypressed
    } // end if window pollevent event

	// Handle the player quitting
	if (Keyboard::isKeyPressed(Keyboard::Escape)) {
		m_Window.close();
	}

    if (state == State::PLAYING) {
        if (Keyboard::isKeyPressed(Keyboard::W) || Keyboard::isKeyPressed(Keyboard::Up) || Keyboard::isKeyPressed(Keyboard::Space)) {
            m_Player.wPressed();
        }
        else {
            m_Player.wReleased();
        }

        if (Keyboard::isKeyPressed(Keyboard::S) || Keyboard::isKeyPressed(Keyboard::Down)) {
            m_Player.sPressed();
        }
        else {
            m_Player.sReleased();
        }

        if (Keyboard::isKeyPressed(Keyboard::A) || Keyboard::isKeyPressed(Keyboard::Left)) {
            m_Player.aPressed();
        }
        else {
            m_Player.aReleased();
        }

        if (Keyboard::isKeyPressed(Keyboard::D) ||Keyboard::isKeyPressed(Keyboard::Right)) {
            m_Player.dPressed();
        }
        else {
            m_Player.dReleased();
        }

        // Fire a bullet
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
            m_Player.shoot(mouseWorldPosition, m_GameTimeTotal);
        } // End fire a bullet
        else if (sf::Mouse::isButtonPressed(sf::Mouse::Right)) {
            m_Player.unshift();
        }
    } // end state::playing
}