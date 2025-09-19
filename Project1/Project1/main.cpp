
#include "SDL.h"
#include "game.h"
#include "fruit.h"
#include "SZ_Timer.h"
#include "window.h"
#include <iostream>

// Fruit Frenzy - Fruit falls from sky, player has to collect it by catching it, fruit moves fast, dont touch "bomb" or game over, 5 points per fruit, 60 seconds.

// Walking SFX
// End game screen?

using namespace std;

int fps = 60;
int desiredDelta = 1000 / fps; // Time we want between frames

int SDL_main(int argc, char* argv[]) {

    Window splashWin;

    if (!splashWin.createWindow("Splash Screen", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, 0)) {
        std::cerr << "Failed to create splash screen window!" << std::endl;
        return 1; // Exit the program if window creation fails
    }

    splashWin.renderSplash(); // Display splash screen

    splashWin.~Window(); // Destroy splash screen

    Game game;


    // Initialize the game
    game.init();

    game.spawnFruits();

    // Main game loop
    while (game.isRunning()) {
        int startTick = SDL_GetTicks(); // Time in ms since SDL started

        // Handle events
        game.handleEvents();

        // Update game state
        game.update();

        // Render the game
        game.render();
        
        int frameTime = SDL_GetTicks() - startTick;
        cout << "Frame Time Performance: " << frameTime << " ms" << endl;


        int delta = SDL_GetTicks() - startTick;
        if (delta < desiredDelta)
        {
            SDL_Delay(desiredDelta - delta);
        }
    }



    // Clean up resources
    game.clean();

    return 0;
}


