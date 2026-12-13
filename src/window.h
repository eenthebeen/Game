#pragma once
#include <SDL3/SDL.h>
#include <iostream>

class Window {
public:
	Window() {
		SDLWindow = SDL_CreateWindow(
			"Hello Window",
			700, 300,
			SDL_WINDOW_RESIZABLE
		);

		// Get the window surface's pixel format details
		const auto* format_details{
			SDL_GetPixelFormatDetails(GetSurface()->format)
		};

		SDL_FillSurfaceRect(
			GetSurface(),
			nullptr,
			SDL_MapRGB(format_details, nullptr, 50, 50, 50)
		);

		SDL_UpdateWindowSurface(SDLWindow);
	}

	SDL_Surface* GetSurface() const {
		return SDL_GetWindowSurface(SDLWindow);
	}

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