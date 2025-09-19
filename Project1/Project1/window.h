#pragma once
#ifndef WINDOW_H
#define WINDOW_H

#include "SDL.h"
#include <iostream>
#include <string>

// I will be using this window class in order to create and destroy the 5 second splash screen.

class Window
{
public:
	Window(); // Constructor
	~Window(); // Deconstructor

	// Boolean return type to handle errors better
	bool createWindow(const std::string& title, int x, int y, int width, int height, Uint32 flags);

	void renderSplash();


	SDL_Window* getWindow() const;

private:

	SDL_Window* splash_window;
	SDL_Texture* splashBackground;
	SDL_Rect* backgroundRect;

};
#endif // !WINDOW_H