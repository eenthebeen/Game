#pragma once
#include <SDL3/SDL.h>
#include <iostream>
using namespace std;

class Rectangle {
public:
	Rectangle(const SDL_Rect& rectangle): rectangle{rectangle} {}

	// Gets and Sets for the two colors
	void set_color(const SDL_Color& new_color) { color = new_color; }
	SDL_Color get_color() const { return color; }
	void set_hover_color(const SDL_Color& new_color) { hover_color = new_color; }
	SDL_Color get_hover_color() const { return hover_color; }

	void handle_event(SDL_Event& event) {
		if (event.type == SDL_EVENT_MOUSE_MOTION) {
			SDL_Point mouse_position{(int)event.motion.x, (int)event.motion.y};
			pointer_hovering = SDL_PointInRect(&mouse_position, &rectangle);
		} else if (event.type == SDL_EVENT_WINDOW_MOUSE_LEAVE) {
			pointer_hovering = false;
		} else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
			if (pointer_hovering && event.button.button == SDL_BUTTON_LEFT) {
				cout  << "A left-click happened on me!\n";
			}
		}
	}

	void render(SDL_Surface* surface) const {
		// Choose between hover color or default color based on bool pointer_hovering
		auto [r, g, b, a]{ pointer_hovering ? hover_color : color };

		// Grab pixel format details (slow but fine)
		const auto* pixel_format = SDL_GetPixelFormatDetails(surface->format);

		// Render the lil rectangle
		SDL_FillSurfaceRect(
			surface,
			&rectangle,
			SDL_MapRGB(pixel_format, nullptr, r, g, b)
		);
	}

private:
	SDL_Rect rectangle;
	SDL_Color color{255, 0, 0, 255};
	SDL_Color hover_color{0, 0, 255, 255};
	bool pointer_hovering{false};
	bool is_within_rectangle(int x, int y) {
		if (x < rectangle.x) return false;
		if (y < rectangle.y) return false;
		if (x > rectangle.x + rectangle.w) return false;
		if (y > rectangle.y + rectangle.h) return false;
		return true;
	}
};