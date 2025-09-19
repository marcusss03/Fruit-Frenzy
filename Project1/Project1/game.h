#pragma once

#include "SDL.h"
#include "SZ_Timer.h"
#include "SDL_ttf.h"
#include "fruit.h"
#include <vector>
#include <SDL_mixer.h>


#ifndef GAME_H
#define GAME_H

class Game {
public:
    Game(); // Constructor
    ~Game(); // Deconstructor

    // Functions to be implemented
    void init();
    void handleEvents();
    void update();
    void render();
    void clean();
    void spawnFruits();
    bool isRunning() const;
    bool checkCollision(const Fruit& fruit) const;
    bool rightKeyPressed;
    bool leftKeyPressed;
    

    // Variables
    int score;

private:
    SDL_Window* game_window;
    SDL_Renderer* game_renderer;
    bool game_running;
    SDL_Rect player;
    SDL_Rect playerSource;
    SZ_Timer timer;
    TTF_Font* font;
    std::vector<Fruit> fruits; 
    SDL_Texture* fruitTexture;
    SDL_Texture* playerTexture;
    SDL_Texture* fpsTexture;
    int fruit_elapsed_time = 0;
    int fruit_spawn_interval = 5000;
    Uint32 lastFruitSpawnTime;
    Mix_Chunk* pickupSFX;
    Mix_Chunk* walkingSFX;
    Mix_Music* gameMusic;

    // FPS-related members
    const int targetFPS = 60;
    SZ_Timer fpsTimer;
    int countedFrames;
    double avgFPS;

    // Function to render FPS on screen
    void renderFPS();

};

#endif // GAME_H
