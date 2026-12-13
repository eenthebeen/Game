#pragma once
#include <SDL3/SDL.h>
#include <iostream>
#include <string>
using namespace std;

#define ERROR_LOGGING

void CheckSDLError(const string& Action) {
#ifdef ERROR_LOGGING
	const char* error{SDL_GetError()};
	if (*error != '\0') {
		cout << Action << " Error: " << error << '\n';
		SDL_ClearError();
	}
#endif
}