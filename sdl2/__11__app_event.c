#include "__11__app_event.h"

void app_event_poll(app_t* app) {
	while (SDL_PollEvent(&app->event)) {
		switch(app->event.type) {
			case SDL_QUIT:
				app_function_quit(app);
				break;
			case SDL_KEYDOWN:
				key_inputs_contexts(app);
				break;
			case SDL_MOUSEBUTTONDOWN:
				mouse_input_buttons(app);	
				mouse_input_textures(app);	
				break;
			case SDL_MOUSEWHEEL:
				mouse_input_wheel(app);
				break;
			//case SDL_WINDOWEVENT:
			//	app_focus(app);
			//	break;
		}
	}

	if (app->context == CONTEXT_INPUT) {
		fgets(app->input, sizeof(app->input), stdin);
		if (app->input[strlen(app->input) - 1] == '\n') {
			app->input[strlen(app->input) -1] = '\0';
		}
		strcpy(app->font[0].text, app->input);
		app->font[0].texture.modified = MODIFIED_YES;
		app->context = app->context_previous;
	}
}

