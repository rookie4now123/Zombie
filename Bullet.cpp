#include "bullet.h"
#include <cmath>
Bullet::Bullet()
{
    m_BulletShape.setSize(sf::Vector2f(20, 20));
}

void Bullet::shoot(float startX, float startY,
                   float targetX, float targetY)
{
    // Keep track of the bullet
    m_InFlight = true;
    m_Position.x = startX;
    m_Position.y = startY;

    // 1. Calculate the angle between player and mouse
    float angle = std::atan2(targetY - startY, targetX - startX);

    // 2. Calculate velocity using Cosine (X) and Sine (Y)
    // This ensures the speed is perfectly constant in all directions
    m_BulletDistanceX = m_BulletSpeed * std::cos(angle);
    m_BulletDistanceY = m_BulletSpeed * std::sin(angle);

    // 3. Set range bounds (Same as before)
    float range = 1000;
    m_MinX = startX - range;
    m_MaxX = startX + range;
    m_MinY = startY - range;
    m_MaxY = startY + range;

    m_BulletShape.setPosition(m_Position);
}
void Bullet::stop()
{
    m_InFlight = false;
}
bool Bullet::isInFlight()
{
    return m_InFlight;
}
FloatRect Bullet::getPosition()
{
    return m_BulletShape.getGlobalBounds();
}
RectangleShape Bullet::getShape()
{
    return m_BulletShape;
}
void Bullet::update(float elapsedTime)
{
    m_Position.x += m_BulletDistanceX * elapsedTime;
    m_Position.y += m_BulletDistanceY * elapsedTime;
    m_BulletShape.setPosition(m_Position);
    if (m_Position.x < m_MinX || m_Position.x > m_MaxX ||
        m_Position.y < m_MinY || m_Position.y > m_MaxY)
    {
        m_InFlight = false;
    }
}