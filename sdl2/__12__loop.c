#include "__12__loop.h"

void loop(app_t* app) {
	while (!app->quit) {
		app_event_poll(app);
		app_refresh(app);
	}
}

