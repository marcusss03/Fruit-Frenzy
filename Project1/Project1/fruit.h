// fruit.h
#pragma once
#ifndef FRUIT_H
#define FRUIT_H

#include "SDL.h"
#include <string>
#include <vector>

class Fruit {
public:
    Fruit(int x, int y, int width, int height, int speed, SDL_Texture* texture, SDL_Renderer* renderer, int type);
    ~Fruit();

    void fruitUpdate();
    void fruitRender(SDL_Renderer* renderer) const;

    int x, y;
    int width, height;
    int speed;
    int type;

    // Declare a vector to store fruit textures
    static std::vector<SDL_Texture*> fruitTextures;
    

private:
    SDL_Rect fruitRect;
    SDL_Texture* fruitTexture;
};

#endif // FRUIT_H
