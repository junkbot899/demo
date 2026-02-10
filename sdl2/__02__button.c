#include "__02__button.h"

void refresh_buttons(app_t* app) {
	for (int i = 0; i < BUTTON_COUNT; i++) {
		SDL_RenderCopy(
			app->renderer,
			app->button[i].texture,
			NULL,
			&app->button[i].self
			);
	}
}

button_t button_init(SDL_Renderer* renderer, int w, int h, int x, int y, char* file_texture, function_app_t function) {
	SDL_Surface* surface = IMG_Load(file_texture);
	button_t button = {
		.function = function,
		.self = {x, y, w, h},
		.texture = SDL_CreateTextureFromSurface(renderer, surface)
	};
	SDL_FreeSurface(surface);
	return button;
}
