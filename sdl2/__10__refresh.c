#include "__10__refresh.h"

void refresh_screen_black(app_t* app) {
	SDL_SetRenderDrawColor(app->renderer, 20, 20, 20, 255);
	SDL_RenderClear(app->renderer);
}

void app_refresh(app_t* app) {
	// Delay ~60Fs^-1.
	SDL_Delay(16);
	refresh_screen_black(app);

	// Shapes.
	// red_square(app);
	refresh_buttons(app);
	textures_refresh(app);
	fonts_refresh(app);

	// FINAL RENDER.
	SDL_RenderPresent(app->renderer);
}
