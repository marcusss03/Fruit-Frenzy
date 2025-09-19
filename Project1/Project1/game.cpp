#include "game.h"
#include "SDL.h"
#include "SZ_Timer.h"
#include "fruit.h"
#include "SDL_image.h"
#include "SDL_mixer.h"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

Game::Game() : game_window(nullptr), game_renderer(nullptr), game_running(false), font(nullptr), fruitTexture(nullptr), playerTexture(nullptr) {
    // Initialize player's position
    player.x = 900;
    player.y = 930;
    player.w = 116;
    player.h = 116;
    timer.resetTicksTimer(); // Initialize the timer
    int score = 0;
    avgFPS = 0;
    countedFrames = 0;
    playerSource = { 0,0,48,48 };
    leftKeyPressed = false;
    rightKeyPressed = false;
}


Game::~Game() {}

void Game::init() {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        // Handle initialization failure
        cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
        game_running = false;
        return;
    }

    // Initialize SDL mixer
    if (Mix_Init(MIX_INIT_MP3) == 0) {
        // Handle error
        cerr << "Mixer initilization failed: " << SDL_GetError() << endl;
        game_running = false;
        return;
    }

    // Initialize open audio device
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        cerr << "Failed to open audio device: " << SDL_GetError() << endl;
        game_running = false;
        return;
    }

    // Set global max volume
    Mix_Volume(-1, MIX_MAX_VOLUME / 2);

    Mix_Music* gameMusic = Mix_LoadMUS("Assets/SFX/Game music.mp3");
    if (!gameMusic) {
        cerr << "Failed to load game music :( " << Mix_GetError() << endl;
        game_running = false;
        return;
    }

    

    int gameMusicChannel = -1;
    Mix_VolumeMusic(MIX_MAX_VOLUME / 2 );

    if (Mix_PlayMusic(gameMusic, 0) == -1) {
        cerr << "Cannot play game music: " << Mix_GetError() << endl;
        game_running = false;
        return;
    }

    pickupSFX = Mix_LoadWAV("Assets/SFX/Pickup.wav");
    if (!pickupSFX) {
        cerr << "Failed to load pickup.wav: " << Mix_GetError() << endl;
        game_running = false;
        return;
    }


    // Get display dimensions
    SDL_DisplayMode DM;
    if (SDL_GetCurrentDisplayMode(0, &DM) != 0) {
        cerr << "SDL_GetCurrentDisplayMode failed: " << SDL_GetError() << std::endl;
        game_running = false;
        return;
    }

    // Set window width and height based on display dimensions
    int windowWidth = DM.w; // Use display width
    int windowHeight = DM.h; // Use display height

    // Create a window
    game_window = SDL_CreateWindow("Marcus Sanghvi - 26944375, Games Programming - CGP2015-2324, Fruit Frenzy", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, SDL_WINDOW_SHOWN);
    if (!game_window) {
        // Handle window creation failure
        cerr << "Window creation failed: " << SDL_GetError() << std::endl;
        game_running = false;
        return;
    }

    // Create a renderer
    game_renderer = SDL_CreateRenderer(game_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!game_renderer) {
        // Handle renderer creation failure
        cerr << "Renderer creation failed: " << SDL_GetError() << std::endl;
        game_running = false;
        return;
    }

    SDL_RenderSetLogicalSize(game_renderer, 1920, 1080);

    if (TTF_Init() != 0) {
        // Handle initialization failure
        std::cerr << "SDL_ttf initialization failed: " << TTF_GetError() << std::endl;
        return;
    }

    font = TTF_OpenFont("Assets/Fonts/Timer.ttf", 48); // Change the path and size as needed
    if (!font) {
        // Handle font loading failure
        cerr << "Failed to load font: " << TTF_GetError() << endl;
        game_running = false;
        return;
    }
    
    fruitTexture = IMG_LoadTexture(game_renderer, "Assets/Fruits/coconut.png"); // Adjust the path accordingly
    if (!fruitTexture) {
        cerr << "Failed to load fruit texture: " << SDL_GetError() << endl;
        game_running = false;
        return;
    }

    playerTexture = IMG_LoadTexture(game_renderer, "Assets/Player/Player.png");
    if (!playerTexture) {
        cerr << "Failed to load player texture: " << SDL_GetError() << endl;
        game_running = false;
        return;
    }


    // Set initial state
    game_running = true;

    timer.resetTicksTimer();
}

bool game_over = false;

void Game::update() {

    if (!game_over) {
        // Get the elapsed time
        int elapsed_time = timer.getTicks();

        // Calculate remaining time
        int remaining_time = 60 - (elapsed_time / 1000); // Total duration is 60 seconds

        // Check if remaining time is less than or equal to 0
        if (remaining_time <= 0) {
            // Set flag to indicate that the game is over
            game_over = true;

            // Write to leaderboard file
            std::ofstream leaderboard("Assets/Leaderboard.txt", std::ios::app);
            leaderboard << "Player Score: " << score << endl;
            leaderboard.close();
        }

        // Increment the time since last fruit spawn
        fruit_elapsed_time += elapsed_time;

        // Check if 5 seconds have passed since the last fruit spawn
        if (fruit_elapsed_time >= fruit_spawn_interval) {
            // Spawn fruits if there are none existing
            spawnFruits();

            // Reset the time since last fruit spawn
            fruit_elapsed_time = 0;
        }

        // Update fruits
        for (auto it = fruits.begin(); it != fruits.end();) {
            // Update fruit position
            it->fruitUpdate();

            // Check if fruit is below the screen
            if (it->y > 1080) {
                // Erase the fruit if it's beyond the screen boundary
                it = fruits.erase(it);
            }
            else {
                // Check for collision with player
                if (checkCollision(*it)) {
                    // If collision detected, remove the fruit
                    it = fruits.erase(it);
                    score += 10;
                    cout << "Added 10 to player score, new total: " << score << endl;

                    //Play SFX
                    Mix_PlayChannel(-1, pickupSFX, 0);
                }
                else {
                    // Otherwise, move to the next fruit
                    ++it;
                }
            }
        }
    }
}


void Game::render() {
    // Start measuring render time
    Uint32 renderStartTime = SDL_GetTicks();

    // Clear the renderer
    SDL_SetRenderDrawColor(game_renderer, 57, 254, 145, 255);
    SDL_RenderClear(game_renderer);

    if (!game_over) {
        // Render the background
        SDL_Texture* backgroundTexture = IMG_LoadTexture(game_renderer, "Assets/Background/background.png");
        if (!backgroundTexture) {
            cerr << "Failed to load background texture: " << SDL_GetError() << endl;
        }
        else {
            SDL_Rect backgroundRect = { 0, 0, 1920, 1080 };
            SDL_RenderCopy(game_renderer, backgroundTexture, nullptr, &backgroundRect);
            SDL_DestroyTexture(backgroundTexture); // Clean up
        }

        // Render the player's texture
        playerSource = { 0, 0, 48, 48 };
        int currentFrame = (SDL_GetTicks() / 100) % 4;

        if (leftKeyPressed) {
            playerSource.y = 48;
            playerSource.x = currentFrame * 48;
        }
        else if (rightKeyPressed) {
            playerSource.y = 96;
            playerSource.x = currentFrame * 48;
        }

        SDL_Rect playerRect = { player.x, player.y, 96,96 };
        SDL_RenderCopy(game_renderer, playerTexture, &playerSource, &playerRect);

        // Render fruits
        for (const auto& fruit : fruits) {
            fruit.fruitRender(game_renderer);
        }

        // Calculate remaining time
        int elapsed_time = timer.getTicks();
        int remaining_time = 60 - (elapsed_time / 1000); // Total duration is 60 seconds

        // Render remaining time on the screen
        SDL_Rect timeRect = { 10, 10, 0, 0 };
        std::string time_text = "Time: " + std::to_string(remaining_time) + "s";
        SDL_Color textColor = { 255, 255, 255, 255 }; // White color
        SDL_Surface* timeSurface = TTF_RenderText_Solid(font, time_text.c_str(), textColor);
        if (timeSurface == nullptr) {
            // Handle error
            std::cerr << "Failed to render time surface: " << TTF_GetError() << std::endl;
        }
        else {
            SDL_Texture* timeTexture = SDL_CreateTextureFromSurface(game_renderer, timeSurface);
            if (timeTexture == nullptr) {
                // Handle error
                std::cerr << "Failed to create time texture: " << SDL_GetError() << std::endl;
            }
            else {
                // Render the time texture
                SDL_Rect timeRect = { 10, 10, timeSurface->w, timeSurface->h }; // Adjust position as needed
                SDL_RenderCopy(game_renderer, timeTexture, nullptr, &timeRect);

                // Clean up
                SDL_DestroyTexture(timeTexture);
                cout << "Time Texture Destroyed" << endl;
            }

            // Clean up
            SDL_FreeSurface(timeSurface);
            cout << "Time Surface Destroyed." << endl;
        }

        // Render player's score on the screen
        SDL_Rect scoreRect = { 1700, 10, 0, 0 };
        std::string score_text = "Score: " + std::to_string(score);
        SDL_Surface* scoreSurface = TTF_RenderText_Solid(font, score_text.c_str(), textColor);
        if (scoreSurface == nullptr) {
            // Handle error
            std::cerr << "Failed to render score surface: " << TTF_GetError() << std::endl;
        }
        else {
            SDL_Texture* scoreTexture = SDL_CreateTextureFromSurface(game_renderer, scoreSurface);
            if (scoreTexture == nullptr) {
                // Handle error
                std::cerr << "Failed to create score texture: " << SDL_GetError() << std::endl;
            }
            else {
                // Render the score texture
                scoreRect.w = scoreSurface->w;
                scoreRect.h = scoreSurface->h;
                SDL_RenderCopy(game_renderer, scoreTexture, nullptr, &scoreRect);

                // Clean up
                SDL_DestroyTexture(scoreTexture);
                cout << "Score Texture Destroyed." << endl;
            }

            // Clean up
            SDL_FreeSurface(scoreSurface);
            cout << "Score Surface Destroyed." << endl;
        }
    }
    else {
        // Game over screen
        SDL_Texture* gameOverTexture = IMG_LoadTexture(game_renderer, "Assets/Background/Game over.png");
        if (!gameOverTexture) {
            cerr << "Failed to load game over screen texture: " << SDL_GetError() << endl;
        }
        else {
            SDL_Rect gameOverRect = { 0, 0, 1920, 1080 };
            SDL_RenderCopy(game_renderer, gameOverTexture, nullptr, &gameOverRect);
            SDL_DestroyTexture(gameOverTexture); // Clean up
            cout << "Game over texture destroyed." << endl;

            // Render player's final score in the middle of the game over screen
            SDL_Rect scoreRect = { 0, 0, 0, 0 };
            std::string score_text = "Final Score: " + std::to_string(score);
            SDL_Color textColor = { 0, 0, 0, 255 }; // Black color
            SDL_Surface* scoreSurface = TTF_RenderText_Solid(font, score_text.c_str(), textColor);
            if (scoreSurface == nullptr) {
                // Handle error
                std::cerr << "Failed to render score surface: " << TTF_GetError() << std::endl;
            }
            else {
                SDL_Texture* scoreTexture = SDL_CreateTextureFromSurface(game_renderer, scoreSurface);
                if (scoreTexture == nullptr) {
                    // Handle error
                    std::cerr << "Failed to create score texture: " << SDL_GetError() << std::endl;
                }
                else {
                    // Calculate position to render score in the middle of the screen
                    scoreRect.w = scoreSurface->w;
                    scoreRect.h = scoreSurface->h;
                    scoreRect.x = (1920 - scoreRect.w) / 2;
                    scoreRect.y = (1080 - scoreRect.h) / 2;

                    // Render the score texture
                    SDL_RenderCopy(game_renderer, scoreTexture, nullptr, &scoreRect);

                    // Clean up
                    SDL_DestroyTexture(scoreTexture);
                    cout << "Score Texture Destroyed." << endl;
                }

                // Clean up
                SDL_FreeSurface(scoreSurface);
                cout << "Score Surface Destroyed." << endl;
            }
        }
    }

    // Present the renderer
    SDL_RenderPresent(game_renderer);

    // Calculate render time
    Uint32 renderEndTime = SDL_GetTicks();
    Uint32 renderDuration = renderEndTime - renderStartTime;

    // If render time is faster than desired frame time, delay to limit FPS
    const Uint32 targetFrameTime = 1000 / targetFPS;
    if (renderDuration < targetFrameTime) {
        SDL_Delay(targetFrameTime - renderDuration);
    }
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            game_running = false;
        }
        else if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
            case SDLK_LEFT:
                // Move the player left
                // Subtract a certain amount from player's x-coordinate
                // Ensure the player does not go beyond the left edge of the screen
                if (player.x > 0) {
                    player.x -= 20;
                    cout << "Left key pressed" << endl;

                    // Set left key pressed flag to true
                    leftKeyPressed = true;
                }
                break;
            case SDLK_RIGHT:
                // Move the player right
                // Add a certain amount to player's x-coordinate
                // Ensure the player does not go beyond the right edge of the screen
                if (player.x + player.w < 1920) {
                    player.x += 20;
                    cout << "Right key pressed" << endl;

                    // Set right key pressed flag to true
                    rightKeyPressed = true;
                }
                break;
            }
        }
        else if (event.type == SDL_KEYUP) {
            switch (event.key.keysym.sym) {
            case SDLK_LEFT:
                // Set left key pressed flag to false
                leftKeyPressed = false;
                break;
            case SDLK_RIGHT:
                // Set right key pressed flag to false
                rightKeyPressed = false;
                break;
            }
        }
    }
}


// Returns true if game is running, easy way to check if open or not
bool Game::isRunning() const {
    return game_running;
}

void Game::clean() {
    // Cleanup resources
    SDL_DestroyRenderer(game_renderer);
    cout << "Renderer Destroyed." << endl;
    SDL_DestroyWindow(game_window);
    cout << "Window Destroyed." << endl;
    SDL_DestroyTexture(fruitTexture);
    cout << "Fruit Texture Destroyed." << endl;
    SDL_DestroyTexture(playerTexture);
    cout << "Player Texture Destroyed." << endl;
    Mix_FreeChunk(pickupSFX);
    cout << "Pickup SDX Destroyed." << endl;
    Mix_FreeMusic(gameMusic);
    cout << "Game Music Destroyed." << endl;
    SDL_Quit();
    cout << "SDL has quitted." << endl;
}

void Game::spawnFruits() {
    // Check if it's time to spawn a new fruit
    Uint32 currentTime = SDL_GetTicks();
    Uint32 timeSinceLastSpawn = currentTime - lastFruitSpawnTime;
    if (timeSinceLastSpawn >= 2000) { // 2 seconds
        // Calculate random X position within the screen boundary
        int screenWidth = 1920;
        int fruitWidth = 32;
        int minX = fruitWidth; // Minimum X position (avoid spawning at the edge)
        int maxX = screenWidth - fruitWidth; // Maximum X position
        int xPos = minX + rand() % (maxX - minX + 1);

        // Calculate initial Y position (spawn above the screen)
        int yPos = -fruitWidth;

        // Load fruit texture
        SDL_Texture* fruitTexture = nullptr; // Declare the texture pointer
        int type = rand() % 3; // Randomize fruit type (0, 1, or 2)
        switch (type) {
        case 0:
            fruitTexture = IMG_LoadTexture(game_renderer, "Assets/Fruits/coconut.png");
            break;
        case 1:
            fruitTexture = IMG_LoadTexture(game_renderer, "Assets/Fruits/cherry.png");
            break;
        case 2:
            fruitTexture = IMG_LoadTexture(game_renderer, "Assets/Fruits/pear.png");
            break;
        default:
            cerr << "Invalid fruit type!" << endl;
            break;
        }

        if (!fruitTexture) {
            cerr << "Failed to load fruit texture: " << SDL_GetError() << endl;
            return;
        }

        // Create the new fruit and add it to the container
        int speed = 11; // DONT MAKE TOO FAST
        Fruit fruit(xPos, yPos, fruitWidth, fruitWidth, speed, fruitTexture, game_renderer, type);
        fruits.push_back(fruit);

        // Update the last fruit spawn time
        lastFruitSpawnTime = currentTime;

        // Destroy the temporary fruit texture
        SDL_DestroyTexture(fruitTexture);
    }
}




bool Game::checkCollision(const Fruit& fruit) const {
    // Bounding box collision detection
    if (player.x < fruit.x + fruit.width &&
        player.x + player.w > fruit.x &&
        player.y < fruit.y + fruit.height &&
        player.y + player.h > fruit.y) {
        // Collision detected
        return true;
    }
    return false;
}














