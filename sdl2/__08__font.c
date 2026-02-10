#include "__08__font.h"
#include "__14__texture.h"

void fonts_refresh(app_t* app) {
	for (int i = 0; i < FONT_COUNT; i++) {
		if (app->font[i].texture.modified == MODIFIED_YES) {
			app->font[i].font = TTF_OpenFont(app->font[i].texture.file, app->font[i].size);
			app->font[i].texture.surface = TTF_RenderText_Blended(app->font[i].font, app->font[i].text, app->font[i].texture.colour);
		}
		texture_refresh(app, &app->font[i].texture);
	}
}

void font_keys(app_t* app) {
	key_inputs_main(app);
	app->key = app->event.key.keysym.sym;
	switch (app->key) {
		case SDLK_i:
			app->context_previous = CONTEXT_FONT;
			app->context = CONTEXT_INPUT;
			printf("[key = i, app => CONTEXT_INPUT]\n");
			break;
	}
}
