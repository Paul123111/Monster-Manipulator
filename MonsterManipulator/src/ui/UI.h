#ifndef UI_h
#define UI_h

#include <SFML/Graphics.hpp>
#include "TextUI.h"

using namespace sf;

class UI
{
private:
	Vector2f resolution;

	// while State::PLAYING
	//Font font;
	TextUI waveText;

	// while State::PAUSED
	TextUI continueText;
	TextUI pausedText;
	
	// menu background
	Texture menuBackgroundTexture;
	Sprite menuBackground;
	TextUI controlsText;

	// while State::GAME_OVER
	TextUI menuText;

	// while State::NEXT_WAVE
	TextUI nextWaveText;

public:
	UI();
	void renderGameUI(RenderWindow& window);
	void renderPausedUI(RenderWindow& window);
	void renderGameOverUI(RenderWindow& window);
	void renderNextWaveUI(RenderWindow& window);
	Text& getWaveText();

};

#endif