#include "window.h"
#include "SDL.h"
#include "SDL_image.h"
#include <iostream>
#include <string>

using namespace std;

// Constructor
Window::Window() : splash_window(nullptr)
{

};

// Deconstructor
Window::~Window()
{
	if (splash_window)
	{
		SDL_DestroyWindow(splash_window);
		cout << "Splash Screen Destroyed." << endl;
	}
}

bool Window::createWindow(const std::string& title, int x, int y, int width, int height, Uint32 flags)
{
	if (SDL_Init(SDL_INIT_VIDEO) != 0)
	{
		std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
		return false;
	}


	// Change flag to fullscreen later
	splash_window = SDL_CreateWindow("Splash Screen", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, 0);
	if (!splash_window) {
		std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
		return false;
	}

	return true;
}

void Window::renderSplash()
{
	SDL_Renderer* splashRen = SDL_CreateRenderer(splash_window, -1, SDL_RENDERER_ACCELERATED);
	SDL_RenderClear(splashRen);

	// Render splash background img
	SDL_Texture* splashBackground = IMG_LoadTexture(splashRen, "Assets/Background/Splash screen.png");
	if (!splashBackground) {
		cerr << "Failed to load splash screen background: " << SDL_GetError() << endl;
	}
	else {
		SDL_Rect backgroundRect = { 0, 0, 800, 600 };
		SDL_RenderCopy(splashRen, splashBackground, nullptr, &backgroundRect);
		
	}

	SDL_RenderPresent(splashRen);
	SDL_Delay(5000);
	SDL_DestroyTexture(splashBackground); // Clean up
	cout << "Splash screen background texture destroyed." << endl;
	SDL_DestroyRenderer(splashRen);
	cout << "Splash Renderer destroyed." << endl;
}

SDL_Window* Window::getWindow() const {
	return splash_window;
}