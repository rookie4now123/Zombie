#include <SFML/Graphics.hpp>
#include "player.h"
#include "ZombieArena.h"
#include <iostream>
using namespace sf;
const int TILESIZE = 50;
int main()
{
    enum class GameState
    {
        PAUSED,
        LEVELING_UP,
        GAME_OVER,
        PLAYING
    };

    VertexArray background;
    background.setPrimitiveType(PrimitiveType::Triangles);
    Texture textureBackground;
    if (!textureBackground.loadFromFile("graphics/background_sheet.png"))
    {
        return -1; // Error loading background texture
    }

    GameState state = GameState::PLAYING;

    Vector2f resolution;
    resolution.x = VideoMode::getDesktopMode().size.x;
    resolution.y = VideoMode::getDesktopMode().size.y;
        resolution.x = 1600;
    resolution.y = 900;
    Texture playerTexture;

    VideoMode vm({1600, 900}, 32);
    // Create and open a window for the game

    RenderWindow window(vm, "Zombie Arena", State::Windowed);
    View mainView(FloatRect({0, 0}, {resolution.x, resolution.y}));
    Clock clock;
    // How long has the PLAYING state been active
    Time gameTimeTotal;
    // Where is the mouse in relation to world coordinates
    Vector2f mouseWorldPosition;
    // Where is the mouse in relation to screen coordinates
    Vector2i mouseScreenPosition;
    // The boundaries of the arena
    IntRect arena;
    if (!playerTexture.loadFromFile("graphics/player.png"))
    {
        // If loading fails, print an error and exit.
        return -1;
    }
    arena.size.x = 1600;
    arena.size.y = 900;
    arena.position.x = -arena.size.x / 2;
    arena.position.y = -arena.size.y / 2;

    createBackground(background, arena);
    Player player(playerTexture); // ✔ Pass texture here
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                {
                    window.close();
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                {
                    if (state == GameState::PLAYING)
                    {
                        state = GameState::PAUSED;
                    }
                    else if (state == GameState::PAUSED)
                    {
                        state = GameState::PLAYING;
                        // Excellent idea to restart clock here to prevent time jumps!
                        clock.restart();
                    }
                    else if (state == GameState::GAME_OVER)
                    {
                        state = GameState::LEVELING_UP;
                        // You might want to reset the game variables (health, score) here too
                        clock.restart();
                    }
                    if (state == GameState::PLAYING)
                    {
                    }
                }
            }
        }
        if (state == GameState::PLAYING)
        {
            if (Keyboard::isKeyPressed(Keyboard::Scancode::W))
            {
                player.moveUp();
            }
            else
            {
                player.stopUp();
            }
            if (Keyboard::isKeyPressed(Keyboard::Scancode::S))
            {
                player.moveDown();
            }
            else
            {
                player.stopDown();
            }
            if (Keyboard::isKeyPressed(Keyboard::Scancode::A))
            {
                player.moveLeft();
            }
            else
            {
                player.stopLeft();
            }
            if (Keyboard::isKeyPressed(Keyboard::Scancode::D))
            {
                player.moveRight();
            }
            else
            {
                player.stopRight();
            }
        }
        if (state == GameState::LEVELING_UP)
        {
            // Check if ANY of the number keys are pressed
            if (Keyboard::isKeyPressed(Keyboard::Scancode::Num1) ||
                Keyboard::isKeyPressed(Keyboard::Scancode::Num2) ||
                Keyboard::isKeyPressed(Keyboard::Scancode::Num3) ||
                Keyboard::isKeyPressed(Keyboard::Scancode::Num4) ||
                Keyboard::isKeyPressed(Keyboard::Scancode::Num5) ||
                Keyboard::isKeyPressed(Keyboard::Scancode::Num6))
            {
                // 1. Change the state
                state = GameState::PLAYING;

                // 2. Determine WHICH upgrade was picked (Optional, see below)
                // if (Keyboard::isKeyPressed(Keyboard::Scancode::Num1)) { /* Increase Fire Rate */ }
                // if (Keyboard::isKeyPressed(Keyboard::Scancode::Num2)) { /* Increase Health */ }

                // 3. Reset the Game Arena and Player

                      arena.position.x = 0;   // Move to 0
        arena.position.y = 0;   // Move to 0
        arena.size.x = 1000;    // Make it 1000 tiles wide
        arena.size.y = 1000;    // Make it 1000 tiles high
        
        // 3. CRITICAL STEP: Re-build the background graphics
        // If you don't call this, the visual background will stay at the old spot,
        // but the player collision (spawn) will move to the new spot.
        createBackground(background, arena);
                player.spawn(arena, resolution, TILESIZE);

                // 4. Restart clock to prevent time jumps
                clock.restart();
            }
            // if (Keyboard::isKeyPressed(Keyboard::Scancode::Num1))
            // {
            //     state = GameState::PLAYING;
            // }
            // if (Keyboard::isKeyPressed(Keyboard::Scancode::Num2))
            // {
            //     state = GameState::PLAYING;
            // }
            // if (Keyboard::isKeyPressed(Keyboard::Scancode::Num3))
            // {
            //     state = GameState::PLAYING;
            // }
            // if (Keyboard::isKeyPressed(Keyboard::Scancode::Num4))
            // {
            //     state = GameState::PLAYING;
            // }
            // if (Keyboard::isKeyPressed(Keyboard::Scancode::Num5))
            // {
            //     state = GameState::PLAYING;
            // }
            // if (Keyboard::isKeyPressed(Keyboard::Scancode::Num6))
            // {
            //     state = GameState::PLAYING;
            // }
            // if(state == GameState::PLAYING)
            // {
            //     arena.position.x = 500;
            //     arena.position.y = 500;
            //     arena.size.x = 0;
            //     arena.size.y = 0;
            //     player.spawn(arena, resolution, TILESIZE);
            //     clock.restart();
            // }
        }

        if (state == GameState::PLAYING)
        {
            // Update the delta time
            Time dt = clock.restart();
            // Update the total game time
            gameTimeTotal += dt;
            // Where is the mouse in relation to the screen
            mouseScreenPosition = Mouse::getPosition();
            // Where is the mouse in relation to the world
            mouseWorldPosition = window.mapPixelToCoords(
                mouseScreenPosition, mainView);
            // Send the mouse world coordinates to the player
            player.update(dt.asSeconds(), mouseWorldPosition);
            Vector2f playerPosition(player.getCenter());
            mainView.setCenter(player.getCenter());
        }
        if (state == GameState::PLAYING)
        {
            // Clear everything from the last frame
            window.clear();

            // Set the main view
            window.setView(mainView);

            // Draw the player
            window.draw(background, &textureBackground);
            window.draw(player.getSprite());
        }
        if (state == GameState::LEVELING_UP)
        {
        }
        if (state == GameState::PAUSED)
        {
        }
        if (state == GameState::GAME_OVER)
        {
        }

        // Show everything we just drew
        window.display();
    }
    return 0;
}