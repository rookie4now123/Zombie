#include "ZombieArena.h"
#include <SFML/Graphics.hpp>
using namespace sf;
int createBackground(VertexArray &rVA, IntRect arena)
{
    const int TILE_SIZE = 50;
    const int TILE_TYPES = 3;

    // 6 vertices per tile (two triangles)
    const int VERTS_PER_TILE = 6;

    int worldWidth  = arena.size.x  / TILE_SIZE;
    int worldHeight = arena.size.y / TILE_SIZE;

    rVA.setPrimitiveType(sf::PrimitiveType::Triangles);
    rVA.resize(worldWidth * worldHeight * VERTS_PER_TILE);

    int currentVertex = 0;
   float startX = (float)arena.position.x;
    float startY = (float)arena.position.y;
    for (int w = 0; w < worldWidth; w++)
    {
        for (int h = 0; h < worldHeight; h++)
        {
                 float x = startX + (w * TILE_SIZE);
            float y = startY + (h * TILE_SIZE);

            // Triangle layout:
            //
            //  v0 ---- v1
            //  |    /  |
            //  |  /    |
            //  v3 ---- v2
            //
            // Tri1: v0, v1, v2
            // Tri2: v0, v2, v3

            // Positions
            sf::Vector2f v0(x,             y);
            sf::Vector2f v1(x + TILE_SIZE, y);
            sf::Vector2f v2(x + TILE_SIZE, y + TILE_SIZE);
            sf::Vector2f v3(x,             y + TILE_SIZE);

            // Determine texture offset
            int textureOffset;
            if (h == 0 || h == worldHeight - 1 || w == 0 || w == worldWidth - 1)
            {
                textureOffset = TILE_TYPES * TILE_SIZE; // wall
            }
            else
            {
                srand((int)time(0) + h * w - h);
                int tileType = rand() % TILE_TYPES;
                textureOffset = tileType * TILE_SIZE;
            }

            sf::Vector2f t0(0,          textureOffset);
            sf::Vector2f t1(TILE_SIZE,  textureOffset);
            sf::Vector2f t2(TILE_SIZE,  textureOffset + TILE_SIZE);
            sf::Vector2f t3(0,          textureOffset + TILE_SIZE);

            // Fill the 6 vertices — two triangles
            rVA[currentVertex + 0] = Vertex{ .position = v0, .color = sf::Color::White, .texCoords = t0 };
            rVA[currentVertex + 1] = Vertex{ .position = v1, .color = sf::Color::White, .texCoords = t1 };
            rVA[currentVertex + 2] = Vertex{ .position = v2, .color = sf::Color::White, .texCoords = t2 };
            rVA[currentVertex + 3] = Vertex{ .position = v0, .color = sf::Color::White, .texCoords = t0 };
            rVA[currentVertex + 4] = Vertex{ .position = v2, .color = sf::Color::White, .texCoords = t2 };
            rVA[currentVertex + 5] = Vertex{ .position = v3, .color = sf::Color::White, .texCoords = t3 };

            currentVertex += VERTS_PER_TILE;
        }
    }

    return TILE_SIZE;
}