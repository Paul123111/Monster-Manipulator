//
//  projectile.hpp
//  Zombie Arena
//
//

#ifndef Projectile_h
#define Projectile_h

#include <SFML/Graphics.hpp>
#include "../components/ColliderComponent.h"
#include <string>
#include "../entities/ActorStats.h"

using namespace sf;

class Projectile
{
private:

    const float RANGE;

    // How fast does a projectile travel?
    const float PROJECTILE_SPEED;

    const int DAMAGE;

    // Where is the projectile?
    Vector2f m_Position;

    // What each projectile looks like
    RectangleShape m_ProjectileShape;
    Texture m_Texture;
    Sprite m_Sprite;

    // Is this projectile currently whizzing through the air?
    bool m_InFlight = false;

    // What fraction of 1 pixel does the projectile travel horizontally and vertically each frame?
    // These values will be derived from m_ProjectileSpeed
    float m_ProjectileDistanceX;
    float m_ProjectileDistanceY;

    // Where is this projectile headed to?
    float m_XTarget;
    float m_YTarget;

    // Some boundaries so the projectile doesn't fly forever
    float m_MaxX = 3000;
    float m_MinX = 0;
    float m_MaxY = 3000;
    float m_MinY = -3000;

    bool m_ShiftProjectile = false;

    float m_Scale = 1.0f;

public:
    // The constructor
    Projectile(int damage, float range, float projectileSpeed, std::string filename, bool shiftProjectile, float scale);
    Projectile(int damage, float range, float projectileSpeed, const Texture& texture, bool shiftProjectile, float scale);
    Projectile(const Projectile& projectile);

    // Stop the projectile
    void stop();

    // Returns the value of m_InFlight
    bool isInFlight();

    // Launch a new projectile
    void shoot(float startX, float startY,
        float xTarget, float yTarget);

    // Tell the calling code where the projectile is in the world
    FloatRect getPosition();

    // Return the actual shape (for drawing)
    RectangleShape getShape();

    // Update the projectile each frame
    void update(float elapsedTime, ColliderComponent* hitboxes, ColliderComponent::Tag tag, ActorStats* actorStats, int numEntities, int& score);

    void render(RenderWindow& window);

    const Texture& getTexture();

};


#endif /* projectile_hpp */



