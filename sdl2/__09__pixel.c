#include "__09__pixel.h"

/*
void pixel_keys(app_t* app) {
	key_inputs_main(app);
	app->key = app->event.key.keysym.sym;
	switch (app->key) {
		case SDLK_LEFT:
			app->x -= 10;
			printf("[key = left, app->x = %d]\n", app->x);
			break;
		case SDLK_RIGHT:
			app->x += 10;
			printf("[key = right, app->x = %d]\n", app->x);
			break;
		case SDLK_DOWN:
			app->y += 10;
			printf("[key = down, app->y = %d]\n", app->y);
			break;
		case SDLK_UP:
			app->y -= 10;
			printf("[key = up, app->y = %d]\n", app->y);
			break;
		case SDLK_z:
			app->side -= 1;
			printf("[key = z, app->side = %d] \n", app->side);
			break;
		case SDLK_x:
			app->side += 1;
			printf("[key = x, app->side = %d] \n", app->side);
			break;
		case SDLK_r:
			app->theta -= 1;
			printf("[key = r, app->theta = %d \n", app->theta);
			break;
		case SDLK_t:
			app->theta += 1;
			printf("[key = t, app->theta = %d] \n", app->theta);
			break;
		case SDLK_e:
			app->theta = 0;
			printf("[key = e, app->theta = %d] \n", app->theta);
			break;
	}
}

void red_square(app_t* app) {
	// Set render colour red.
	SDL_SetRenderDrawColor(app->renderer, 255, 0, 0, 255);
	// Draw a red square.
	for (int i = -app->side/2; i < app->side/2; i++) {
		for (int j = -app->side/2; j < app->side/2; j++) {
			/ *
			 * Rotation Matrix
			 * +-           -+   +- -+   +-                -+   +-        -+
			 * | cos0, -sin0 | * | x | = | cos0*x + -sin0*y | + | x-offset |
			 * | sin0,  cos0 |   | y |   | sin0*x +  cos0*y |   | y-offset |
			 * +-           -+   +- -+   +-                -+   +-        -+
			 * /
			int x = cos(app->theta*M_PI/180)*(i)-sin(app->theta*M_PI/180)*(j)+app->x;
			int y = sin(app->theta*M_PI/180)*(i)+cos(app->theta*M_PI/180)*(j)+app->y;
			SDL_RenderDrawPoint(app->renderer, x, y);
		}
	}
}
*/
