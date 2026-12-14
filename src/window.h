#pragma once
#include <SDL3/SDL.h>
#include "ErrorHandling.h"
//#include <iostream>

class Window {
public:
	Window() {
		SDLWindow = SDL_CreateWindow(
			"Hello Window",
			get_width(), get_height(), 
			0
		);
	
		// Check for errors in window creation
	#ifdef ERROR_LOGGING
		CheckSDLError("Creating Window");
	#endif
	}

	int get_width() const { return 700; }
	int get_height() const { return 300; }

	void render() {
		// Get the window surface's pixel format details
		const auto* format_details{
			SDL_GetPixelFormatDetails(GetSurface()->format)
		};

		// Clear the buffer with [dark gray]
		SDL_FillSurfaceRect(
			GetSurface(),
			nullptr,
			SDL_MapRGB(format_details, nullptr, 50, 50, 50)
		);
	}

	void update() {
		SDL_UpdateWindowSurface(SDLWindow);
	}

	// Retrieve the window's current surface pointer
	SDL_Surface* GetSurface() const {
		SDL_Surface* surface = SDL_GetWindowSurface(SDLWindow);
	#ifdef ERROR_LOGGING
		CheckSDLError("Getting Surface");
	#endif
		return surface;
	}

	// Manage memory / destructor
	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	~Window() {
		if(SDLWindow&& SDL_WasInit(SDL_INIT_VIDEO)) {
			SDL_DestroyWindow(SDLWindow);
		}
	}

private:
	SDL_Window* SDLWindow{nullptr};
};