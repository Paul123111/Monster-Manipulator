#include "Projectile.h"
#include "../components/ColliderComponent.h"
#include <iostream>
#include "../holders/TextureHolder.h"
#include <string>
#include "../holders/PlayerHolder.h"

// The constructor - credits to zombie arena
Projectile::Projectile(int damage, float range, float projectileSpeed, std::string filename, bool shiftProjectile, float scale) :
    DAMAGE(damage), RANGE(range), PROJECTILE_SPEED(projectileSpeed), m_ShiftProjectile(shiftProjectile), m_Scale(scale)
{
    m_ProjectileShape.setSize(Vector2f(m_Scale*5, m_Scale*5));
    m_ProjectileShape.setOrigin(Vector2f(m_Scale * 2.5f, m_Scale * 2.5f));
    m_Texture = TextureHolder::GetTexture(filename);
    m_Sprite.setTexture(m_Texture);
    m_Sprite.setScale(m_Scale, m_Scale);
    m_Sprite.setOrigin(4, 4);
    m_InFlight = false;
}

Projectile::Projectile(int damage, float range, float projectileSpeed, const Texture& texture, bool shiftProjectile, float scale) : DAMAGE(damage), RANGE(range), PROJECTILE_SPEED(projectileSpeed), m_ShiftProjectile(shiftProjectile), m_Scale(scale)
{
    m_ProjectileShape.setSize(Vector2f(m_Scale * 5, m_Scale * 5));
    m_ProjectileShape.setOrigin(Vector2f(m_Scale * 2.5f, m_Scale * 2.5f));
    m_Texture = texture;
    m_Sprite.setTexture(m_Texture);
    m_Sprite.setOrigin(4, 4);
    m_Sprite.setScale(m_Scale, m_Scale);
    m_InFlight = false;
}

Projectile::Projectile(const Projectile& projectile) : 
    RANGE(projectile.RANGE), PROJECTILE_SPEED(projectile.PROJECTILE_SPEED), DAMAGE(projectile.DAMAGE), m_ShiftProjectile(projectile.m_ShiftProjectile), m_Scale(projectile.m_Scale)
{
    m_ProjectileShape.setSize(Vector2f(projectile.m_Scale * 5, projectile.m_Scale * 5));
    m_ProjectileShape.setOrigin(Vector2f(projectile.m_Scale * 2.5f, projectile.m_Scale * 2.5f));
    
    m_Texture = projectile.m_Texture;
    m_Sprite.setTexture(m_Texture);
    m_Sprite.setOrigin(4, 4);
    m_Sprite.setScale(projectile.m_Scale, projectile.m_Scale);
    m_InFlight = false;
}

void Projectile::shoot(float startX, float startY,
    float targetX, float targetY )
{

    // keep track of the Projectile
    m_InFlight = true;
    m_Position.x = startX;
    m_Position.y = startY;

    float gradient = 0;

    // Calculate the gradient of the flight path
    if (startX - targetX != 0) {
        gradient =  (startY - targetY) / (startX - targetX);
    }


    // Any gradient less than 0 needs to be positive
    if (gradient < 0) {
        gradient *= -1;
    }

    // Calculate the ratio between x and y
    float ratioXY = PROJECTILE_SPEED / (1 + gradient);

    // set the speed horizontally and vertically
    m_ProjectileDistanceY = ratioXY * gradient;
    m_ProjectileDistanceX = (ratioXY);

    // point the Projectile in the right direction
    // if target is behind player, send Projectile backwards per frame
    // negative x will move from right to left, negative y sends it up

    if (targetX < startX) {
        m_ProjectileDistanceX *= -1;
    }

    if (targetY < startY) {
        m_ProjectileDistanceY *= -1;
    }

    // set a max range of 1000 pixels from player
    m_MinX = startX - RANGE;
    m_MaxX = startX + RANGE;
    m_MinY = startY - RANGE;
    m_MaxY = startY + RANGE;

    // position the Projectile ready to be drawn
    m_ProjectileShape.setPosition(m_Position);
    m_Sprite.setPosition(m_Position);

}

void Projectile::stop()
{
    m_InFlight = false;
}

bool Projectile::isInFlight()
{
    return m_InFlight;
}

FloatRect Projectile::getPosition()
{
    return m_ProjectileShape.getGlobalBounds();
}

RectangleShape Projectile::getShape()
{
    return m_ProjectileShape;
}

void Projectile::update(float elapsedTime, ColliderComponent* hitboxes, ColliderComponent::Tag tag, ActorStats* actorStats, int numEntities, int& score)
{
    // update the Projectile position variables
    m_Position.x += m_ProjectileDistanceX * elapsedTime;
    m_Position.y += m_ProjectileDistanceY * elapsedTime;

    // Move the Projectile
    m_ProjectileShape.setPosition(m_Position);
    m_Sprite.setPosition(m_Position);

    // check if projectile has hit valid target
    for (int i = 0; i < numEntities; i++) {
        if (hitboxes[i].getCollider()->getGlobalBounds().intersects(getPosition()) && hitboxes[i].getTag() == tag && m_InFlight && actorStats[i].isAlive()) {
            m_InFlight = false;
            hitboxes[i].hit(DAMAGE);

            if (tag == ColliderComponent::Tag::alienRanger) {
                score += 10;
            }

            if (m_ShiftProjectile) {
                // convert actor stats to components
                /*PlayerHolder::getPlayer().shift(400, 900, TextureHolder::GetTexture("graphics/AlienSpritesheet.png"), 
                    hitboxes[i]->getCollider()->getGlobalBounds(), RangedAttack(50, 400, 1000, 5, "sound/PlayerLaserGun.wav", "graphics/AlienBullet.png", false, 3), *hitboxes[i], 7);*/
                PlayerHolder::getPlayer().shift(actorStats[i], hitboxes[i]);
            }
        }
    }

    // Has the Projectile gone out of range?
    if (m_Position.x < m_MinX || m_Position.x > m_MaxX || m_Position.y < m_MinY || m_Position.y > m_MaxY) {
        m_InFlight = false;
    }

    //std::cout << hitboxes[0]->getTag() << tag << std::endl;

}

void Projectile::render(RenderWindow& window) {
    if (isInFlight()) {
        window.draw(m_Sprite);
        //window.draw(m_ProjectileShape);
    }
}

const Texture& Projectile::getTexture() {
    return m_Texture;
}
