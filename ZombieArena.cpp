#include <sstream>
#include <SFML/Graphics.hpp>
#include "player.h"
#include "ZombieArena.h"
#include "TextureHolder.h"
#include <iostream>
#include "Bullet.h"
#include "Pickup.h"

using namespace sf;

int main()
{
    srand((int)time(0));
    TextureHolder holder;
    enum class GameState
    {
        PAUSED,
        LEVELING_UP,
        GAME_OVER,
        PLAYING
    };
    Pickup healthPickup(1);
    Pickup ammoPickup(2);
    int score = 0;
    int hiScore = 0;

    VertexArray background;
    background.setPrimitiveType(PrimitiveType::Triangles);
    Texture textureBackground = TextureHolder::GetTexture(
        "graphics/background_sheet.png");
    // Texture textureBackground;
    // if (!textureBackground.loadFromFile("graphics/background_sheet.png"))
    // {
    //     return -1; // Error loading background texture
    // }

    GameState state = GameState::GAME_OVER;

    Vector2f resolution;
    resolution.x = VideoMode::getDesktopMode().size.x;
    resolution.y = VideoMode::getDesktopMode().size.y;
    resolution.x = 1600;
    resolution.y = 900;
    Texture playerTexture;

    VideoMode vm({1600, 900}, 32);
    // Create and open a window for the game

    RenderWindow window(vm, "Zombie Arena", State::Windowed);
    window.setVerticalSyncEnabled(true);
    window.setKeyRepeatEnabled(false);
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
    Player player("graphics/player.png"); // ✔ Pass texture here
    int numZombies;
    int numZombiesAlive;
    Zombie *zombies = nullptr;
    // 100 bullets should do
    const int BULLET_NUMBER = 100;
    Bullet bullets[BULLET_NUMBER];

    int currentBullet = 0;
    int bulletsSpare = 24;
    int bulletsInClip = 6;
    int clipSize = 6;
    float fireRate = 1;
    // When was the fire button last pressed?
    Time lastPressed;
    // Hide the mouse pointer and replace it with crosshair
    window.setMouseCursorVisible(false);

    Texture textureCrosshair = TextureHolder::GetTexture("graphics/crosshair.png");
    Texture textureGameOver = TextureHolder::GetTexture("graphics/background.png");
    Texture textureAmmoIcon = TextureHolder::GetTexture("graphics/ammo_icon.png");
    Sprite spriteCrosshair(textureCrosshair);
    Sprite spriteGameOver(textureGameOver);
    Sprite spriteAmmoIcon(textureAmmoIcon);
    spriteAmmoIcon.setPosition({20, 980});
    spriteGameOver.setPosition({0, 0});
    spriteCrosshair.setOrigin({25, 25});

    Font font;
    if (!font.openFromFile("fonts/zombiecontrol.ttf"))
    {
        // If loading fails, print an error and exit.
        return -1;
    }
    Text pausedText(font, "Press Enter \nto continue", 135);
    pausedText.setFillColor(Color::White);
    pausedText.setPosition({400, 400});
    Text gameOverText(font, "Press Enter to play", 125);
    gameOverText.setFillColor(Color::White);
    gameOverText.setPosition({250, 850});
    std::stringstream levelUpStream;
    levelUpStream << "1- Increased rate of fire" << "\n2- Increased clip size(next reload)" << "\n3- Increased max health" << "\n4- Increased run speed" << "\n5- More and better health pickups" << "\n6- More and better ammo pickups";
    Text levelUpText(font, levelUpStream.str(), 80);
    levelUpText.setFillColor(Color::White);
    levelUpText.setPosition({150, 250});
    Text ammoText(font);
    ammoText.setCharacterSize(55);
    ammoText.setFillColor(Color::White);
    ammoText.setPosition({200, 980});

    Text scoreText(font);
    scoreText.setCharacterSize(55);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition({20, 0});

    Text hiScoreText(font);
    hiScoreText.setCharacterSize(55);
    hiScoreText.setFillColor(Color::White);
    hiScoreText.setPosition({1400, 0});
    std::stringstream s;
    s << "Hi Score:" << hiScore;
    hiScoreText.setString(s.str());

    Text zombiesRemainingText(font);
    zombiesRemainingText.setCharacterSize(55);
    zombiesRemainingText.setFillColor(Color::White);
    zombiesRemainingText.setPosition({1500, 980});
    zombiesRemainingText.setString("Zombies: 100");

    int wave = 0;
    Text waveNumberText(font, "Wave: 0", 55);
    waveNumberText.setFillColor(Color::White);
    waveNumberText.setPosition({1250, 980});

    // Health bar
    RectangleShape healthBar;
    healthBar.setFillColor(Color::Red);
    healthBar.setPosition({450, 980});
    View hudView(FloatRect({0, 0}, {1920, 1080}));

    int framesSinceLastHUDUpdate = 0;
    int fpsMeasurementFrameInterval = 1000;
    // Create a couple of pickups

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
                else if (Keyboard::isKeyPressed(Keyboard::Scancode::R))
                {
                    if (state == GameState::PLAYING)
                    {
                        int bulletsNeeded = clipSize - bulletsInClip;
                        // 2. Only reload if the clip is actually not full
                        if (bulletsNeeded > 0)
                        {
                            if (bulletsSpare >= bulletsNeeded)
                            {
                                // We have enough ammo to fill the clip completely
                                bulletsInClip = clipSize;
                                bulletsSpare -= bulletsNeeded; // Only subtract what we used
                            }
                            else if (bulletsSpare > 0)
                            {
                                // We don't have enough to fill it, so put everything we have in
                                bulletsInClip += bulletsSpare;
                                bulletsSpare = 0;
                            }
                            else
                            {
                                // More here soon?!
                            }
                        }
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
            if (Mouse::isButtonPressed(Mouse::Button::Left))
            {
                if (gameTimeTotal.asMilliseconds() - lastPressed.asMilliseconds() > 1000 / fireRate && bulletsInClip > 0)
                {
                    bullets[currentBullet].shoot(
                        player.getCenter().x, player.getCenter().y,
                        mouseWorldPosition.x, mouseWorldPosition.y);
                    currentBullet++;
                    if (currentBullet > 99)
                    {
                        currentBullet = 0;
                    }
                    lastPressed = gameTimeTotal;
                    bulletsInClip--;
                }
            }
            if (state == GameState::PLAYING)
            {
                // Update the delta time
                Time dt = clock.restart();
                // Update the total game time
                gameTimeTotal += dt;
                // Where is the mouse in relation to the screen
                mouseScreenPosition = Mouse::getPosition(window);
                // Where is the mouse in relation to the world
                mouseWorldPosition = window.mapPixelToCoords(
                    mouseScreenPosition, mainView);
                spriteCrosshair.setPosition(mouseWorldPosition);
                // Send the mouse world coordinates to the player
                player.update(dt.asSeconds(), mouseWorldPosition);
                Vector2f playerPosition(player.getCenter());
                mainView.setCenter(player.getCenter());
                for (int i = 0; i < numZombies; i++)
                {
                    if (zombies[i].isAlive())
                    {
                        zombies[i].update(dt.asSeconds(), playerPosition);
                    }
                }
                // Update any bullets that are in-flight
                for (int i = 0; i < 100; i++)
                {
                    if (bullets[i].isInFlight())
                    {
                        bullets[i].update(dt.asSeconds());
                    }
                }
                healthPickup.update(dt.asSeconds());
                ammoPickup.update(dt.asSeconds());

                for (int i = 0; i < BULLET_NUMBER; i++)
                {
                    for (int j = 0; j < numZombies; j++)
                    {
                        if (bullets[i].isInFlight() && zombies[j].isAlive())
                        {
                            if (bullets[i].getPosition().findIntersection(zombies[j].getPosition()))
                            {
                                bullets[i].stop();
                                if (zombies[j].hit())
                                {
                                    score += 10;
                                    if (score >= hiScore)
                                    {
                                        hiScore = score;
                                    }
                                    numZombiesAlive--;
                                    // When all the zombies are dead (again)
                                    if (numZombiesAlive == 0)
                                    {
                                        state = GameState::LEVELING_UP;
                                    }
                                }
                            }
                        }
                    }
                }

                for (int i = 0; i < numZombies; i++)
                {
                    if (player.getPosition().findIntersection(zombies[i].getPosition()) && zombies[i].isAlive())
                    {
                        if (player.hit(gameTimeTotal))
                        {
                            // More here later
                        }
                        if (player.getHealth() <= 0)
                        {
                            state = GameState::GAME_OVER;
                        }
                    }
                }
                // Has the player touched health pickup
                if (player.getPosition().findIntersection(healthPickup.getPosition()) && healthPickup.isSpawned())
                {
                    player.increaseHealthLevel(healthPickup.gotIt());
                }
                // Has the player touched ammo pickup
                if (player.getPosition().findIntersection(ammoPickup.getPosition()) && ammoPickup.isSpawned())
                {
                    bulletsSpare += ammoPickup.gotIt();
                }
                healthBar.setSize(Vector2f(player.getHealth() * 3, 50));
                framesSinceLastHUDUpdate++;
                if (framesSinceLastHUDUpdate > fpsMeasurementFrameInterval)
                {
                    std::stringstream ssAmmo;
                    std::stringstream ssScore;
                    std::stringstream ssHiScore;
                    std::stringstream ssWave;
                    std::stringstream ssZombiesAlive;
                    // Update the ammo text
                    ssAmmo << bulletsInClip << "/" << bulletsSpare;
                    ammoText.setString(ssAmmo.str());
                    // Update the score text
                    ssScore << "Score:" << score;
                    scoreText.setString(ssScore.str());
                    // Update the high score text
                    ssHiScore << "Hi Score:" << hiScore;
                    hiScoreText.setString(ssHiScore.str());
                    // Update the wave
                    ssWave << "Wave:" << wave;
                    waveNumberText.setString(ssWave.str());
                    // Update the high score text
                    ssZombiesAlive << "Zombies:" << numZombiesAlive;
                    zombiesRemainingText.setString(ssZombiesAlive.str());
                    framesSinceLastHUDUpdate = 0;
                }
            }
        }
        if (state == GameState::LEVELING_UP)
        {
            // Check if ANY of the number keys are pressed
            if (Keyboard::isKeyPressed(Keyboard::Scancode::F1) ||
                Keyboard::isKeyPressed(Keyboard::Scancode::Num2) ||
                Keyboard::isKeyPressed(Keyboard::Scancode::Num3) ||
                Keyboard::isKeyPressed(Keyboard::Scancode::Num4) ||
                Keyboard::isKeyPressed(Keyboard::Scancode::Num5) ||
                Keyboard::isKeyPressed(Keyboard::Scancode::Num6))
            {
                // 1. Change the state
                state = GameState::PLAYING;

                arena.position.x = 0; // Move to 0
                arena.position.y = 0; // Move to 0
                arena.size.x = 1000;  // Make it 1000 tiles wide
                arena.size.y = 1000;  // Make it 1000 tiles high

                int tilesize = createBackground(background, arena);
                healthPickup.setArena(arena);
                ammoPickup.setArena(arena);
                player.spawn(arena, resolution, tilesize);
                numZombies = 110;
                // Delete the previously allocated memory (if it exists)
                delete[] zombies;
                zombies = createHorde(numZombies, arena);
                numZombiesAlive = numZombies;
                // 4. Restart clock to prevent time jumps
                clock.restart();
            }
        }

        if (state == GameState::PLAYING)
        {
            // Clear everything from the last frame
            window.clear();

            // Set the main view
            
            window.setView(mainView);

            // Draw the player
            window.draw(background, &textureBackground);
            for (int i = 0; i < numZombies; i++)
            {
                window.draw(zombies[i].getSprite());
            }

            for (int i = 0; i < 100; i++)
            {
                if (bullets[i].isInFlight())
                {
                    window.draw(bullets[i].getShape());
                }
            }

            window.draw(player.getSprite());
            if (ammoPickup.isSpawned())
                window.draw(ammoPickup.getSprite());
            if (healthPickup.isSpawned())
                window.draw(healthPickup.getSprite());
            window.draw(spriteCrosshair);
            window.setView(hudView);
            // Draw all the HUD elements
            window.draw(spriteAmmoIcon);
            window.draw(ammoText);
            window.draw(scoreText);
            window.draw(hiScoreText);
            window.draw(healthBar);
            window.draw(waveNumberText);
            window.draw(zombiesRemainingText);
        }
        if (state == GameState::LEVELING_UP)
        {
         
            window.draw(spriteGameOver);
            window.draw(levelUpText);
        }
        if (state == GameState::PAUSED)
        {
            window.draw(pausedText);
        }
        if (state == GameState::GAME_OVER)
        {
            window.setView(hudView);
            window.draw(spriteGameOver);
window.draw(gameOverText);
window.draw(scoreText);
window.draw(hiScoreText);
        }

        // Show everything we just drew
        window.display();
    }
    return 0;
}