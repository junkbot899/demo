#include "__07__key_inputs.h"

void key_inputs_main(app_t* app) {
	app->key = app->event.key.keysym.sym;
	switch (app->key) {
		case SDLK_q:
			app_function_quit(app);
			break;
		case SDLK_m:
			printf("[key = m, app => CONTEXT_MAIN]\n");
			app->context = CONTEXT_MAIN;
			break;
		case SDLK_c:
			console_app(app);
			break;
	}
}

void key_inputs_context_select(app_t* app) {
	app->key = app->event.key.keysym.sym;
	switch (app->key) {
		case SDLK_f:
			printf("[key = f, app => CONTEXT_FONT]\n");
			app->context = CONTEXT_FONT;
			break;
		/*
		case SDLK_p:
			printf("[key = p, app => CONTEXT_PIXEL]\n");
			app->context = CONTEXT_PIXEL;
			break;
		*/
		case SDLK_t:
			printf("[key = t, app => CONTEXT_TEXTURE]\n");
			app->context = CONTEXT_TEXTURE;
			break;
		case SDLK_y:
			printf("[key = y, app => CONTEXT_TEXTURE_TEST]\n");
			app->context = CONTEXT_TEXTURE_TEST;
			break;
	}
}

void key_inputs_contexts(app_t* app) {
	switch (app->context) {
		case CONTEXT_MAIN:
			key_inputs_context_select(app);
			break;
		case CONTEXT_FONT:
			font_keys(app);
			break;
		/*
		case CONTEXT_PIXEL:
			pixel_keys(app);
			break;
		*/
		case CONTEXT_TEXTURE:
			texture_keys(app, &app->font[0].texture);
			break;
		case CONTEXT_TEXTURE_TEST:
			texture_keys(app, &app->texture[0]);
			break;
	}
}
