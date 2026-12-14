#pragma once
#include <SDL3/SDL.h>
#include "rectangle.h"
using namespace std;

class UI {
public:
	void render(SDL_Surface* surface) const {
		A.render(surface);
		B.render(surface);
	}

	void handle_event(SDL_Event& event) {
		A.handle_event(event);
		B.handle_event(event);
	}
private:
	Rectangle A = SDL_Rect{50, 50, 50, 50};
	Rectangle B = SDL_Rect{150, 50, 50, 50};
};