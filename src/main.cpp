#include<SDL3/SDL.h>
#include<SDL3/SDL_main.h>
#include <iostream>
#include <string>
#include "window.h"
#include "rectangle.h"
//#include<SDL3_image/SDL_image.h>
//#include<SDL3_ttf/SDL_ttf.h>
using namespace std;

void handle_mouse_motion(SDL_MouseMotionEvent& event, Window& window) {
	float left_edge_distance = event.x;
	float top_edge_distance = event.y;
	float right_edge_distance = window.get_width() - event.x;
	float bottom_edge_distance = window.get_height() - event.y;

	cout << "Mouse moved - " 
		<< "x: " << left_edge_distance 
		<< ", y: " << bottom_edge_distance << '\n';
}

void handle_mouse_input(SDL_MouseButtonEvent& event) {
	if (event.button == SDL_BUTTON_LEFT && event.down) {
		cout << "Left button pressed\n";
	} else if ( event.button == SDL_BUTTON_LEFT) {
		cout << "Left button released\n";
	} else if ( event.button == SDL_BUTTON_MIDDLE && event.down) {
		cout << "Middle button pressed\n";
	} else if ( event.button == SDL_BUTTON_MIDDLE) {
		cout << "Middle button released\n";
	} else if ( event.button == SDL_BUTTON_RIGHT && event.down) {
		cout << "Right button pressed\n";
	} else if ( event.button == SDL_BUTTON_RIGHT) {
		cout << "Right button released\n";
	} else if ( event.button == SDL_BUTTON_X1 && event.down) {
		cout << "Back button pressed\n";
	} else if ( event.button == SDL_BUTTON_X1) {
		cout << "Back button released\n";
	} else if ( event.button == SDL_BUTTON_X2 && event.down) {
		cout << "Forward button pressed\n";
	} else if ( event.button == SDL_BUTTON_X2) {
		cout << "Forward button released\n";
	}
}

void handle_event(SDL_Event& event, Window& window) {
	if (event.type == SDL_EVENT_MOUSE_MOTION) {
		handle_mouse_motion(event.motion, window);
	} else if (event.type == SDL_EVENT_WINDOW_MOUSE_ENTER) {
		cout << "Mouse Entered Window\n";
	} else if (event.type == SDL_EVENT_WINDOW_MOUSE_LEAVE) {
		cout << "Mouse Left Window\n";
	} else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN || event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
		handle_mouse_input(event.button);
	} else if (event.type == SDL_EVENT_KEY_DOWN) {
		cout << "Key pressed\n";
	}
}

int main(int, char**) {
	// Initialize
	SDL_Init(SDL_INIT_VIDEO);
	Window game_window;
	SDL_Event event;
	Rectangle rectangle{SDL_Rect{50, 50, 50, 50}};

	// Application loop
	while (true) {
		// Process all events
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				SDL_Quit;
				return 0;
			}
			rectangle.handle_event(event);
			handle_event(event, game_window);
		}

		// Update objects

		// Render frame
		game_window.render();
		rectangle.render(game_window.GetSurface());
		game_window.update();
	}

	// Shutdown (unreachable with SDL_EVENT_QUIT detection)
	SDL_Quit();
	return 0;
}