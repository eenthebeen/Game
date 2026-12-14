#include<SDL3/SDL.h>
#include<SDL3/SDL_main.h>
#include <iostream>
#include <string>
#include "Window.h"
//#include<SDL3_image/SDL_image.h>
//#include<SDL3_ttf/SDL_ttf.h>
using namespace std;

void handle_event(SDL_Event& event) {
	if (event.type == SDL_EVENT_MOUSE_MOTION) {
		cout << "Mouse moved\n";
	} else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
		cout << "Mouse clicked\n";
	} else if (event.type == SDL_EVENT_KEY_DOWN) {
		cout << "Key pressed\n";
	}
}

int main(int, char**) {
	// Initialize
	SDL_Init(SDL_INIT_VIDEO);
	Window game_window;
	SDL_Event event;

	// Application loop
	while (true) {
		// Process all events
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				SDL_Quit;
				return 0;
			}
			handle_event(event);
		}

		// Update objects

		// Render frame
		game_window.render();
		// [Draw the back buffer]
		game_window.update();
	}

	// Shutdown (unreachable with SDL_EVENT_QUIT detection)
	SDL_Quit();
	return 0;
}