//------------------------------------------
// Engine.cpp - for running the game loop
//------------------------------------------

#include "Engine.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include "../entities/EnemySpawner.h"

using namespace sf;

Engine::Engine() : m_Window(VideoMode(1920, 1080),
    "Monster Manipulator", getWindowStyle(currentWindowMode)),
    m_MainView(sf::FloatRect(0, 0, VideoMode::getDesktopMode().width, VideoMode::getDesktopMode().height)),
    hudView(sf::FloatRect(0, 0, VideoMode::getDesktopMode().width, VideoMode::getDesktopMode().height)),
    tilemapComponent(64, 4, 128, "graphics/Background4.png"),
    leftBoundary(64, 1, 1, "graphics/Ground2.png"),
    rightBoundary(64, 1, 1, "graphics/Ground2.png")
{

    // Get the screen resolution and create an SFML window
    m_Resolution.x = VideoMode::getDesktopMode().width;
    m_Resolution.y = VideoMode::getDesktopMode().height;

    // setting up platforms and terrain
    m_PlatformTextures.loadFromFile("graphics/Ground2.png");
    m_Platforms.push_back(Ground({ PLAYER_BOUNDS.left, 900, PLAYER_BOUNDS.width+64, 200 }, m_PlatformTextures, false));
    /*m_Platforms.push_back(Ground({ PLAYER_BOUNDS.left-(17*64), -1000, (17 * 64), 2000 }, m_PlatformTextures, false));
    m_Platforms.push_back(Ground({ -1000, 900, 4000, 200 }, m_PlatformTextures, false));*/

    m_PlatformTextures.loadFromFile("graphics/Platform2.png");
    //m_Platforms.push_back(Ground({ 64*5, 64*12, 64*5, 64 }, m_PlatformTextures, true));
   /* m_Platforms.push_back(Ground({ 64 * 22, 64 * 12, 64 * 5, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ 64 * 5, 64 * 10, 64 * 5, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ 64 * 22, 64 * 10, 64 * 5, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ 64 * 5, 64 * 8, 64 * 5, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ 64 * 22, 64 * 8, 64 * 5, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ 64 * 5, 64 * 6, 64 * 5, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ 64 * 22, 64 * 6, 64 * 5, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ 64 * 5, 64 * 4, 64 * 5, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ 64 * 22, 64 * 4, 64 * 5, 64 }, m_PlatformTextures, true));*/
    //m_Platforms.push_back(Ground({ PLAYER_BOUNDS.left, 64*2, PLAYER_BOUNDS.width+64, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ PLAYER_BOUNDS.left, 64*5, PLAYER_BOUNDS.width+64, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ PLAYER_BOUNDS.left, 64*8, PLAYER_BOUNDS.width+64, 64 }, m_PlatformTextures, true));
    m_Platforms.push_back(Ground({ PLAYER_BOUNDS.left, 64*11, PLAYER_BOUNDS.width+64, 64 }, m_PlatformTextures, true));
    //m_Platforms.push_back(Ground({ 100, 800, 64 * 6, 64 }, m_PlatformTextures, true));
    
    //RangedAttack rangedAttack = RangedAttack(100, 400, 300, 300, 2, "sound/LaserGun.wav", "graphics/AlienBullet.png", false);;
    srand((int)time(0));
    /*for (int i = 0; i < 5; i++) {
        float health = 10 + (rand() % 200);
        m_Enemies[i] = new Enemy(ActorStats(health, health, 300 + rand() % 400, 700 + rand() % 100, 1 + rand() % 9, 2 + (rand() % 8), 2000,
            200 + rand() % 100, 0.5 + rand() % 3, false, 1 + rand() % 5, "graphics/AlienSpritesheet.png", "graphics/AlienBullet.png", { 0, 0, 16, 27 }, "sound/LaserGun.wav"), 500 + rand() % 200, 200 + rand() % 800, 100 + rand() % 400,
            ColliderComponent::Tag::alienRanger);
    }*/

    //for (int i = 0; i < 6; i++) {
    //    m_Enemies[i] = new Enemy(200 + rand() % 300, 400 + rand() % 400, "graphics/AlienRanger.png", { 0, 0, 16, 20 }, 200 + rand() % 800, 100 + rand() % 400);
    //}

    music.openFromFile("sound/BackgroundMusic.mp3");
    music.setLoop(true);
    music.play();

    m_BackgroundTexture.loadFromFile("graphics/Background.png");
    IntRect backgroundShape = { -2000, -2000, 9000, 4000 };
    tilemapComponent.createBackground(backgroundShape);

    IntRect boundaryShape = { PLAYER_BOUNDS.left - (17 * 64), -1000, (17 * 64), 2200 };
    leftBoundary.createBackground(boundaryShape);

    boundaryShape = { PLAYER_BOUNDS.left + PLAYER_BOUNDS.width+64, -1000, (17 * 64), 2200 };
    rightBoundary.createBackground(boundaryShape);

    //std::cout << sizeof(m_Player);

    //m_Player.shift(() m_Enemies);

    medkit = new Projectile(-100, 100, 0, "graphics/Bullet.png", false, 10);

}

void Engine::setActorStats(int numberEnemies)
{
    delete[] m_Enemies;
    //delete[] m_AllActors;
    //delete[] m_Stats;
    m_AllActors = new ColliderComponent[numberEnemies + 1];
    m_Stats = new ActorStats[numberEnemies + 1];
}

// starts game loop
void Engine::run() {
    while (m_Window.isOpen()) {
        input();
        update();
        draw();
    }

    delete[] m_Enemies;

    music.stop();
}

sf::Uint32 Engine::getWindowStyle(const WindowMode& mode) {
    switch (mode) {
    case WindowMode::BORDERLESS:
        return sf::Style::None;
        break;
    case WindowMode::FULLSCREEN:
        return sf::Style::Fullscreen;
        break;
    case WindowMode::WINDOWED:
        return sf::Style::Default;
        break;
    }
    return sf::Style::Default;
}

// cycles window to BORDERLESS -> FULLSCREEN -> WINDOWED -> BORDERLESS etc
void Engine::cycleWindowMode() {
    m_Window.close();
    switch (currentWindowMode) {
    case WindowMode::BORDERLESS:
        currentWindowMode = WindowMode::FULLSCREEN;
        m_Window.create(VideoMode(1920, 1080), "Monster Manipulator", getWindowStyle(currentWindowMode));
        break;
    case WindowMode::FULLSCREEN:
        currentWindowMode = WindowMode::WINDOWED;
        m_Window.create(VideoMode(1920, 1080), "Monster Manipulator", getWindowStyle(currentWindowMode));
        break;
    case WindowMode::WINDOWED:
        currentWindowMode = WindowMode::BORDERLESS;
        m_Window.create(VideoMode(1920, 1080), "Monster Manipulator", getWindowStyle(currentWindowMode));
        break;
    } // end switch
}
