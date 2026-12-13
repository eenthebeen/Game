#include<SDL3/SDL.h>
#include<SDL3/SDL_main.h>
#include <iostream>
#include <string>
#include "Window.h"
//#include<SDL3_image/SDL_image.h>
//#include<SDL3_ttf/SDL_ttf.h>

int main(int, char**) {
	SDL_Init(SDL_INIT_VIDEO);
	Window game_window;

	bool is_running = true;
	SDL_Event event;
	while(is_running) {
		while(SDL_PollEvent(&event)) {
			if(event.type == SDL_EVENT_QUIT) {
				is_running = false;
			}
		}
	}
	
	SDL_Quit();
	return 0;
}