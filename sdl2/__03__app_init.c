#include "__03__app_init.h"

app_t app_init(void) {

	SDL_Init(SDL_INIT_VIDEO);
	TTF_Init();

	// Window.
	int WIDTH_WINDOW = 800;
	int HEIGHT_WINDOW = 400;
	SDL_Window* window = SDL_CreateWindow(
			"Graphics Demo SDL2",
			SDL_WINDOWPOS_CENTERED,
			SDL_WINDOWPOS_CENTERED,
			WIDTH_WINDOW,
			HEIGHT_WINDOW,
			SDL_WINDOW_RESIZABLE);

	// Renderer.
	SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);

	// Buttons.
	button_t button_close = button_init(renderer, 40, 40, 0, 0, "textures/texture_button_close.jpg", app_function_quit);
	button_t button_test = button_init(renderer, 40, 40, 0, 40, "textures/texture_button_test.jpg", app_function_test);

	// ELRONMONOSPACE
	SDL_Point centre = {0, 0};
	SDL_Color white = {255, 255, 255};
	SDL_Rect self = {550, 550, 0, 0};
	
	texture_t tex_elron = {0};
	tex_elron.centre = centre;
	tex_elron.centre_index = CENTRE_TL;
	tex_elron.colour = white;
	tex_elron.file = "fonts/Elronmonospace.ttf";
	tex_elron.flip = SDL_FLIP_NONE;
	tex_elron.flip_index = FLIP_NONE;
	tex_elron.function = texture_toggle_flip;
	tex_elron.modified = MODIFIED_YES;
	tex_elron.moved = MODIFIED_NO;
	tex_elron.ref = self;
	tex_elron.rotation = 0.0;
	tex_elron.self = self;
	tex_elron.scale_factor = __100__PERCENT;

	font_t elron_monospace = {0};
	elron_monospace.texture = tex_elron;
	elron_monospace.size = 100;
	char text[100] = "ELRON-MONOSPACE";
	strcpy(elron_monospace.text, text);

	texture_t test = {0};
	test.centre = centre;
	test.centre_index = CENTRE_TL;
	test.file = "textures/texture_test.jpg";
	test.flip = SDL_FLIP_NONE;
	test.flip_index = FLIP_NONE;
	test.function = texture_toggle_flip;
	test.modified = MODIFIED_YES;
	test.moved = MODIFIED_NO;
	SDL_Rect test_self = {10, 10, 0, 0};
	test.ref = test_self;
	test.rotation = 0.0;
	test.self = test_self;
	test.scale_factor = __100__PERCENT;

	// App.
	app_t app = {
		.button = {
			button_close,
			button_test
		},
		.console_status = -1,
		.context = CONTEXT_MAIN,
		.event = {0},
		.flip_options = {
			SDL_FLIP_NONE,
			SDL_FLIP_HORIZONTAL,
			SDL_FLIP_VERTICAL
		},
		.focused = 0,
		.font = {
			elron_monospace
		},
		.key = 0,
		.quit = 0,
		.renderer = renderer,
		.texture = {
			test
		},
		.window = window
	};
	
	return app;
}
