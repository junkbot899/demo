#include "__06__focus.h"

void app_focus(app_t* app) {
	switch (app->event.window.event) {
		case SDL_WINDOWEVENT_FOCUS_GAINED:
			app->focused = 1;
			printf("[focus = gained]\n");
			break;
		case SDL_WINDOWEVENT_FOCUS_LOST:
			app->focused = 0;
			printf("[focus = lost]\n");
	}
}
