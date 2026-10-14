//-------------------------------------------------
//    **** Engine.h - Monster Manipulator ****
//-------------------------------------------------

// Credits - engine notes from moodle

#ifndef engine_h
#define engine_h

#include <SFML/Graphics.hpp>
#include "../gameobjects/Ground.h"
#include <vector>
#include "../components/SpriteComponent.h"
#include "../entities/Enemy.h"
#include "../holders/PlayerHolder.h"
#include "../holders/SoundHolder.h"
#include "../holders/TextureHolder.h"
#include "../components/TilemapComponent.h"
#include "../holders/FontHolder.h"
#include <memory>
#include "../ui/UI.h"
#include <sstream>

class Engine
{
private:
	void input();
	void update();
	void draw();

	TextureHolder m_TextureHolder;
	SoundHolder m_SoundHolder;
	PlayerHolder m_PlayerHolder;
	FontHolder m_FontPlayer;

	//EnemySpawner m_EnemySpawner;

	Player& m_Player = PlayerHolder::getPlayer();

	TilemapComponent tilemapComponent;
	sf::Texture m_BackgroundTexture;
	sf::VertexArray m_BackgroundArray;

	TilemapComponent leftBoundary;
	TilemapComponent rightBoundary;

	sf::Texture platformTexture;
	sf::Sprite platformSprite;

	sf::Texture m_PlatformTextures;
	std::vector<Ground> m_Platforms;

	UI m_Ui;
	int wave;

	Projectile* medkit;

	const sf::IntRect PLAYER_BOUNDS = { 64, 100, 5000, 620 };

	Time m_GameTimeTotal;

	int numEnemies;
	Enemy* m_Enemies = nullptr;

	int framesSinceLastHUDUpdate = 101;
	int fpsMeasurementFrameInterval = 100;

	int score = 0;

	enum class WindowMode {FULLSCREEN, BORDERLESS, WINDOWED};
	WindowMode currentWindowMode = WindowMode::BORDERLESS;

	ColliderComponent* m_AllActors; // both enemies and player
	ActorStats* m_Stats;

	//Actor* testArray[6];

	sf::Vector2f m_Resolution;
	sf::RenderWindow m_Window;
	
	float mainViewX = 0;
	float mainViewY = 0;
	sf::View m_MainView;
	sf::Clock m_Clock;

	sf::View hudView;

	sf::Vector2f mouseWorldPosition;

	sf::Music music;

	// states from zombie arena
	enum class State { PAUSED, NEXT_WAVE, GAME_OVER, PLAYING };
	State state = State::GAME_OVER;

	//SpriteComponent test = SpriteComponent("graphics/PrototypeTiles.png");

public:
	void run();
	Engine();
	//~Engine() { delete[] m_AllActors; delete[] m_Stats; };

	void setActorStats(int numberEnemies);
	static sf::Uint32 getWindowStyle(const WindowMode& mode);
	void cycleWindowMode();
};

#endif

