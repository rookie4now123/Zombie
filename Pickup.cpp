#include "Pickup.h"
#include "TextureHolder.h"
Pickup::Pickup(int type) : m_Type{type},
                           m_Sprite(TextureHolder::GetTexture(
                               (type == 1) ? "graphics/health_pickup.png" : "graphics/ammo_pickup.png"))
{
    m_Value = (type == 1) ? HEALTH_START_VALUE : AMMO_START_VALUE;
    m_Sprite.setOrigin({25, 25});
    m_SecondsToLive = START_SECONDS_TO_LIVE;
    m_SecondsToWait = START_WAIT_TIME;
}

void Pickup::setArena(IntRect arena)
{ // Copy the details of the arena to the pickup's m_Arena
    m_Arena.position.x = arena.position.x + 50;
    m_Arena.size.x = arena.size.x - 50;
    m_Arena.position.y = arena.position.y + 50;
    m_Arena.size.y = arena.size.y - 50;
    spawn();
}

void Pickup::spawn()
{
    // Spawn at a random location
    float x = (rand() % m_Arena.size.x) + m_Arena.position.x;
    float y = (rand() % m_Arena.size.y) + m_Arena.position.y;
    m_SecondsSinceSpawn = 0;
    m_Spawned = true;
    m_Sprite.setPosition({x, y});
}

FloatRect Pickup::getPosition()
{
    return m_Sprite.getGlobalBounds();
}
Sprite Pickup::getSprite()
{
    return m_Sprite;
}
bool Pickup::isSpawned()
{
    return m_Spawned;
}

int Pickup::gotIt()
{
    m_Spawned = false;
    m_SecondsSinceDeSpawn = 0;
    return m_Value;
}

void Pickup::update(float elapsedTime)
{
    if (m_Spawned)
    {
        m_SecondsSinceSpawn += elapsedTime;
    }
    else
    {
        m_SecondsSinceDeSpawn += elapsedTime;
    }
    // Do we need to hide a pickup?
    if (m_SecondsSinceSpawn > m_SecondsToLive && m_Spawned)
    {
        // Remove the pickup and put it somewhere else
        m_Spawned = false;
        m_SecondsSinceDeSpawn = 0;
    }
    // Do we need to spawn a pickup
    if (m_SecondsSinceDeSpawn > m_SecondsToWait && !m_Spawned)
    {
        // spawn the pickup and reset the timer
        spawn();
    }
}

void Pickup::upgrade()
{
    m_Value += (m_Type == 1) ? (HEALTH_START_VALUE * 0.5) 
                                : (AMMO_START_VALUE * 0.5);
    // Make them more frequent and last longer
    m_SecondsToLive += (START_SECONDS_TO_LIVE / 10);
    m_SecondsToWait -= (START_WAIT_TIME / 10);
}