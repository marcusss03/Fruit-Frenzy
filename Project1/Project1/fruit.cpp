// fruit.cpp
#include "fruit.h"
#include "game.h"
#include "SDL_image.h"
#include <iostream>

// Initialize the static member variable
std::vector<SDL_Texture*> Fruit::fruitTextures;

Fruit::Fruit(int x, int y, int width, int height, int speed, SDL_Texture* texture,SDL_Renderer* renderer, int type)
    : x(x), y(y), width(64), height(64), speed(speed), type(type), fruitTexture(texture) {

    fruitRect.x = 0;
    fruitRect.y = 0;
    fruitRect.w = 64;
    fruitRect.h = 64;

    // Load texture based on the type
    switch (type) {
    case 0:
        fruitTexture = IMG_LoadTexture(renderer, "Assets/Fruits/coconut.png");
        break;
    case 1:
        fruitTexture = IMG_LoadTexture(renderer, "Assets/Fruits/cherry.png");
        break;
    case 2:
        fruitTexture = IMG_LoadTexture(renderer, "Assets/Fruits/pear.png");
        break;
    default:
        // Handle error or provide a default texture
        texture = nullptr;
        break;
    }
}

Fruit::~Fruit() {
    // Clean up fruit textures
    for (auto texture : fruitTextures) {
        SDL_DestroyTexture(texture);
    }
}

void Fruit::fruitUpdate() {
    // Update fruit position according to its set speed.
    y += speed;
}

void Fruit::fruitRender(SDL_Renderer* renderer) const {
    // Debugging and logging
    std::cout << "Rendering fruit at position (" << x << ", " << y << ") with size (" << width << "x" << height << ")" << std::endl;

    // Use the single texture for all fruits
    SDL_Texture* texture = fruitTexture;

    // Debugging and logging
    if (!texture) {
        std::cerr << "Error: Fruit texture is null!" << std::endl;
        return;
    }

    // Set the destination rectangle for rendering
    SDL_Rect destRect = { x, y, width, height };

    // Render the texture onto the renderer
    SDL_RenderCopy(renderer, texture, nullptr, &destRect);
}
