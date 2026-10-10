//---------------------------------
//    **** DRAW THE FRAME ****
//---------------------------------

// Credits - engine notes from moodle

#include "Engine.h"
#include <iostream>
#include <SFML/Graphics.hpp>

using namespace sf;

void Engine::draw() {
	if (state == State::PLAYING) {
		m_Window.clear();

		m_Window.setView(m_MainView);

		tilemapComponent.Render(m_Window);
		leftBoundary.Render(m_Window);
		rightBoundary.Render(m_Window);

		//m_Window.draw(platformSprite);

		for (auto iter = m_Platforms.begin(); iter < m_Platforms.end(); ++iter) {
			//m_Window.draw(iter->getIntRect());
			iter->getTilemap().Render(m_Window);
		}

		medkit->render(m_Window);

		//test.Render(m_Window);

		for (int i = 0; i < numEnemies; i++) {
			m_Enemies[i].render(m_Window);
		}

		m_Player.render(m_Window);

		//m_Ui.renderHealthBars(m_Window);

		// UI
		m_Window.setView(hudView);

		m_Ui.renderGameUI(m_Window);

	} // end if (state == State::PLAYING)
	else if (state == State::PAUSED) {
		m_Window.setView(hudView);
		m_Window.clear();
		m_Ui.renderPausedUI(m_Window);
	} // end if (state == State::PAUSED)
	else if (state == State::GAME_OVER) {
		m_Window.setView(hudView);
		m_Window.clear();
		m_Ui.renderGameOverUI(m_Window);
	} // end if (state == State::GAME_OVER)
	else if (state == State::NEXT_WAVE) {
		m_Window.setView(hudView);
		m_Window.clear();
		m_Ui.renderNextWaveUI(m_Window);
	} // end if (state == State::NEXT_WAVE)

	m_Window.display();
}