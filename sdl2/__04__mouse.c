#include "__04__mouse.h"

void mouse_input_button(app_t* app, button_t button) {
	if (app->event.button.x >= button.self.x && app->event.button.x <= button.self.x + button.self.w && \
			app->event.button.y >= button.self.y && app->event.button.y <= button.self.y + button.self.h) {
		button.function(app);
	}
}

void mouse_input_buttons(app_t* app) {
	for (int i = 0; i < BUTTON_COUNT; i++) {
		mouse_input_button(app, app->button[i]);
	}
}

void mouse_input_textures(app_t* app) {
	for (int i = 0; i < TEXTURE_COUNT; i++) {
		app->texture[i].function(app, &app->texture[i]);
	}
}

void mouse_input_wheel(app_t* app) {
	switch (app->event.wheel.x) {
		case -1:
			printf("[scroll = left]\n");
			break;
		case 0:
			// No movement horizontal.
			break;
		case 1:
			printf("[scroll = right]\n");

	}
	switch (app->event.wheel.y) {
		case -1:
			printf("[scroll = down]\n");
			break;
		case 0:
			// No movement vertical.
			break;
		case 1:
			printf("[scroll = up]\n");
	}
}
