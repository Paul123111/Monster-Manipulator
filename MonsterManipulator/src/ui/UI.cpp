#include "UI.h"
#include "../holders/TextureHolder.h"

UI::UI() {
	// Get the screen resolution and create an SFML window
	resolution.x = VideoMode::getDesktopMode().width;
	resolution.y = VideoMode::getDesktopMode().height;

	waveText = TextUI("Wave: ", Color::White, 40, false, 10, 10);
	pausedText = TextUI("Game Paused", Color::White, 80, true, resolution.x/2.0f, (resolution.y/2.0f)-200);
	continueText = TextUI("Press enter to continue", Color::White, 40, true, resolution.x / 2.0f, (resolution.y / 2.0f) - 100);
	controlsText = TextUI("Arrow Keys/WASD to move, jump and drop through platforms!\n"
					   "Return Key/Q to pause, ESC to exit game.\n"
					   "Left Click to shoot, Right Click/Z to unshift back into robot.\n"
						"Shapeshift into aliens by shooting at them!\n"
						"F11 to cycle between borderless windowed, fullscreen, and windowed", Color::White, 30, true, resolution.x / 2.0f, (resolution.y / 2.0f));

	menuBackgroundTexture = TextureHolder::GetTexture("graphics/PrototypeTiles.png");
	menuBackground.setTexture(menuBackgroundTexture);
	menuBackground.setTextureRect({96, 64, 32, 32});
	menuBackground.setScale(resolution.x/32.0f, resolution.y/32.0f);

	menuText = TextUI("Monster Manipulator", Color::White, 100, true, resolution.x / 2.0f, (resolution.y / 2.0f)-220);

	nextWaveText = TextUI("Wave Completed!", Color::White, 100, true, resolution.x / 2.0f, (resolution.y / 2.0f) - 220);
}

void UI::renderGameUI(RenderWindow& window) {
	waveText.render(window);
}

void UI::renderPausedUI(RenderWindow& window) {
	window.draw(menuBackground);
	pausedText.render(window);
	continueText.render(window);
	controlsText.render(window);
}

void UI::renderGameOverUI(RenderWindow& window) {
	window.draw(menuBackground);
	menuText.render(window);
	continueText.render(window);
	controlsText.render(window);
}

void UI::renderNextWaveUI(RenderWindow& window) {
	window.draw(menuBackground);
	nextWaveText.render(window);
	continueText.render(window);
}

Text& UI::getWaveText() {
	return waveText.getText();
}