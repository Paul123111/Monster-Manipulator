//---------------------------------
// **** UPDATE THE FRAME ****
//---------------------------------

// Credits - engine notes from moodle

#include "Engine.h"

void Engine::update() {
	if (state == State::PLAYING) {
		Time dt = m_Clock.restart();
		// this stops delta time jumps: eg when a window is dragged
		if (dt.asSeconds() > 0.1f) {
			dt = Time::Zero;
		}
		m_GameTimeTotal += dt;
		float dtAsSeconds = dt.asSeconds();

		if (!m_Player.getStats().isAlive()) {
			state = State::GAME_OVER;
		}

		// restrict camera Y at boundaries
		if (m_Player.getCenter().y < 500) {
			mainViewY = m_Player.getCenter().y;
		}
		else {
			mainViewY = 500;
		}

		// restrict cameraX at boundaries
		if (m_Player.getCenter().x < PLAYER_BOUNDS.left + 750) {
			mainViewX = PLAYER_BOUNDS.left + 750;
		}
		else if (m_Player.getCenter().x > PLAYER_BOUNDS.left + PLAYER_BOUNDS.width - 730) {
			mainViewX = PLAYER_BOUNDS.left + PLAYER_BOUNDS.width - 730;
		}
		else {
			mainViewX = m_Player.getCenter().x;
		}

		m_MainView.setCenter(mainViewX, mainViewY);

		/*ColliderComponent& collider = m_Player.getColliderComponent();
		ActorStats& stats = m_Player.getStats();*/
		//std::cout << &collider << ", " << &m_Player.getColliderComponent() << std::endl;


		m_AllActors[0] = m_Player.getColliderComponent();
		m_Stats[0] = m_Player.getStats();

		//ColliderComponent& collider = m_Enemies[i - 1]->getColliderComponent();
		for (int i = 1; i <= numEnemies; i++) {
			m_AllActors[i] = m_Enemies[i - 1].getColliderComponent();

			//ActorStats& stats = m_Enemies[i-1]->getStats();
			m_Stats[i] = m_Enemies[i - 1].getStats();
		}

		// Convert mouse position to world coordinates of mainView
		mouseWorldPosition = m_Window.mapPixelToCoords(Mouse::getPosition(m_Window), m_MainView);

		for (int i = 0; i < numEnemies; i++) {
			m_Enemies[i].update(dtAsSeconds, m_Platforms, m_Player, PLAYER_BOUNDS, m_GameTimeTotal);
			m_Enemies[i].getAttack()->update(dtAsSeconds, m_AllActors, ColliderComponent::Tag::robot, m_Stats, numEnemies + 1, score);
			m_Enemies[i].animate(m_GameTimeTotal, 200);
		}

		int aliveCount = 0;
		for (int i = 0; i < numEnemies; i++) {
			if (m_Enemies[i].getStats().isAlive()) {
				aliveCount++;
			}
		}

		if (aliveCount == 0) {
			state = State::NEXT_WAVE;
		}

		m_Player.lookAtMouse(mouseWorldPosition);
		m_Player.update(dtAsSeconds, m_Platforms, PLAYER_BOUNDS);
		m_Player.animate(m_GameTimeTotal, 300);

		m_Player.getAttack()->update(dtAsSeconds, m_AllActors, ColliderComponent::Tag::alienRanger, m_Stats, numEnemies+1, score);

		medkit->update(dtAsSeconds, m_AllActors, ColliderComponent::Tag::robot, m_Stats, numEnemies + 1, score);


		// from zombieArena
		// Increment the number of frames since the last HUD calculation
		framesSinceLastHUDUpdate++;

		// Calculate FPS every fpsMeasurementFrameInterval frames
		if (framesSinceLastHUDUpdate > fpsMeasurementFrameInterval) {

			// Update game HUD text
			std::stringstream ssWave;

			// Update the wave
			ssWave << "Wave: " << wave <<
				"\nAtk: " << m_Player.getStats().getDamage() <<
				"\nFire Rate: " << m_Player.getStats().getFireRateRef() <<
				"\nBullet Size: " << m_Player.getStats().getBulletScale() <<
				"\nMove Speed: " << m_Player.getStats().getSpeedRef() <<
				"\nJump Height: " << m_Player.getStats().getJumpSpeedRef() <<
				"\nSize: " << m_Player.getStats().getScaleRef() <<
				"\nScore: " << score;
			m_Ui.getWaveText().setString(ssWave.str());

			framesSinceLastHUDUpdate = 0;


		} // End HUD update
	} // end if (state == State::PLAYING)

}