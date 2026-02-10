#include "__14__texture.h"


void texture_stats(texture_t* texture) {
	printf("\033[8A");
	printf("TEXTURE\n");
	printf("[.ref.x %d , .self.x %d]\n", texture->ref.x, texture->self.x);
	printf("[.ref.y %d , .self.y %d]\n", texture->ref.y, texture->self.y);
	printf("[.ref.w %d , .self.w %d]\n", texture->ref.w, texture->self.w);
	printf("[.ref.h %d , .self.h %d]\n", texture->ref.h, texture->self.h);
	printf("[.rotation     = %f]\n", texture->rotation);
	printf("[.scale_factor = %d]\n", texture->scale_factor);
	printf("[.centre_index = %d]\n", texture->centre_index);
	fflush(stdout);
}

void texture_origin(app_t* app, texture_t* texture) {
	SDL_SetRenderDrawColor(app->renderer, 0, 255, 255, 128);
	
	SDL_RenderDrawLine(
			app->renderer,
			texture->self.x + texture->centre.x,
			texture->self.y + texture->centre.y,
			texture->self.x + texture->centre.x - RADIUS_CROSS_HAIR,
			texture->self.y + texture->centre.y
			);
	
	SDL_RenderDrawLine(
			app->renderer,
			texture->self.x + texture->centre.x,
			texture->self.y + texture->centre.y,
			texture->self.x + texture->centre.x + RADIUS_CROSS_HAIR,
			texture->self.y + texture->centre.y
			);
	
	SDL_RenderDrawLine(
			app->renderer,
			texture->self.x + texture->centre.x,
			texture->self.y + texture->centre.y,
			texture->self.x + texture->centre.x,
			texture->self.y + texture->centre.y - RADIUS_CROSS_HAIR
			);
	
	SDL_RenderDrawLine(
			app->renderer,
			texture->self.x + texture->centre.x,
			texture->self.y + texture->centre.y,
			texture->self.x + texture->centre.x,
			texture->self.y + texture->centre.y + RADIUS_CROSS_HAIR
			);
}

void texture_refresh(app_t* app, texture_t* texture) {
	if (texture->modified == MODIFIED_YES) {
		SDL_DestroyTexture(texture->texture);
		texture->texture = SDL_CreateTextureFromSurface(app->renderer, texture->surface);
		SDL_QueryTexture(texture->texture, NULL, NULL, &texture->self.w, &texture->self.h);
		texture->ref.w = texture->self.w;
		texture->ref.h = texture->self.h;
		SDL_FreeSurface(texture->surface);
		texture->modified = MODIFIED_NO;
	}

	SDL_RenderCopyEx(
		app->renderer,
		texture->texture,
		NULL,
		&texture->self,
		texture->rotation,
		&texture->centre,
		texture->flip
		);


	texture_origin(app, texture);
}

void textures_refresh(app_t* app) {
	for (int i = 0; i < TEXTURE_COUNT; i++) {
		if (app->texture[i].modified == MODIFIED_YES) {
			app->texture[i].surface = IMG_Load(app->texture[i].file);
			app->texture[i].texture = SDL_CreateTextureFromSurface(app->renderer, app->texture[i].surface);
		}
		texture_refresh(app, &app->texture[i]);
	}
}

void texture_scale(texture_t* texture, int increment) {
	texture->scale_factor += increment;
	texture->self.w = (texture->ref.w * texture->scale_factor) / __100__PERCENT;
	texture->self.h = (texture->ref.h * texture->scale_factor) / __100__PERCENT;
	
	switch (texture->centre_index) {
		case CENTRE_TL:
			texture->self.x = texture->ref.x;
			texture->self.y = texture->ref.y;
			break;
		case CENTRE_CT:
			texture->self.x = texture->ref.x - (texture->self.w - texture->self.w / HALF);
			texture->centre.x = (texture->self.w - texture->self.w / HALF);
			break;
		case CENTRE_TR:
			texture->self.x = texture->ref.x - texture->self.w;
			texture->centre.x = texture->self.w;
			break;
		case CENTRE_CR:
			texture->self.x = texture->ref.x - texture->self.w;
			texture->self.y = texture->ref.y - (texture->self.h - texture->self.h / HALF);
			texture->centre.x = texture->self.w;
			texture->centre.y = (texture->self.h - texture->self.h / HALF);
			break;
		case CENTRE_BR:
			texture->self.x = texture->ref.x - texture->self.w;
			texture->self.y = texture->ref.y - texture->self.h;
			texture->centre.x = texture->self.w;
			texture->centre.y = texture->self.h;
			break;
		case CENTRE_CB:
			texture->self.x = texture->ref.x - (texture->self.w - texture->self.w / HALF);
			texture->self.y = texture->ref.y - texture->self.h;
			texture->centre.x = (texture->self.w - texture->self.w / HALF);
			texture->centre.y = texture->self.h;
			break;
		case CENTRE_BL:
			texture->self.x = texture->ref.x;
			texture->self.y = texture->ref.y - texture->self.h;
			texture->centre.x = CENTRE_ORIGIN;
			texture->centre.y = texture->self.h;
			break;
		case CENTRE_CL:
			texture->self.x = texture->ref.x;
			texture->self.y = texture->ref.y - (texture->self.h - texture->self.h / HALF);
			texture->centre.x = CENTRE_ORIGIN;
			texture->centre.y = (texture->self.h - texture->self.h / HALF);
			break;
		case CENTRE_CC:
			texture->self.x = texture->ref.x - (texture->self.w - texture->self.w / HALF);
			texture->self.y = texture->ref.y - (texture->self.h - texture->self.h / HALF);
			texture->centre.x = (texture->self.w - texture->self.w / HALF);
			texture->centre.y = (texture->self.h - texture->self.h / HALF);
			break;
	}
	
	texture_stats(texture);
}

void texture_toggle_centre(texture_t* texture) {
	
	texture->centre_index++;

	switch (texture->centre_index) {
		case INCREMENT_DOWN_TOO_FAR:
			texture->centre_index = CENTRE_CC;
			break;
		case CENTRE_COUNT:
			texture->centre_index = CENTRE_TL;
			break;
	}
	
	switch (texture->centre_index) {
		case CENTRE_TL:
			texture->self.x = texture->ref.x;
			texture->self.y = texture->ref.y;
			texture->centre.x = CENTRE_ORIGIN;
			texture->centre.y = CENTRE_ORIGIN;
			break;
		case CENTRE_CT:
			texture->self.x -= (texture->self.w - texture->self.w / HALF);
			texture->centre.x = (texture->self.w - texture->self.w / HALF);
			break;
		case CENTRE_TR:
			texture->self.x -= texture->self.w / HALF;
			texture->centre.x = texture->self.w;
			break;
		case CENTRE_CR:
			texture->self.y -= texture->self.h / HALF;
			texture->centre.y = (texture->self.h - texture->self.h / HALF);
			break;
		case CENTRE_BR:
			texture->self.y -= (texture->self.h - texture->self.h / HALF);
			texture->centre.y = texture->self.h;
			break;
		case CENTRE_CB:
			texture->self.x += texture->self.w / HALF;
			texture->centre.x = (texture->self.w - texture->self.w / HALF);
			break;
		case CENTRE_BL:
			texture->self.x += (texture->self.w - texture->self.w / HALF);
			texture->centre.x = CENTRE_ORIGIN;
			break;
		case CENTRE_CL:
			texture->self.y += texture->self.h / HALF;
			texture->centre.y = (texture->self.h - texture->self.h / HALF);
			break;
		case CENTRE_CC:
			texture->self.x -= texture->self.w / HALF;
			texture->centre.x = (texture->self.w - texture->self.w / HALF);
			break;
	}
	
	texture_stats(texture);
}

void texture_toggle_flip(app_t* app, texture_t* texture) {
	texture->flip_index++;
	
	switch (texture->flip_index) {
		case FLIP_COUNT:
			texture->flip_index = FLIP_NONE;
			break;
	}
	
	texture->flip = app->flip_options[texture->flip_index];
	texture_stats(texture);
}

void texture_move_hz(texture_t* texture, int increment) {
	texture->ref.x += increment;
	texture->self.x += increment;
	texture->moved = MODIFIED_YES;
	texture_stats(texture);
}

void texture_move_ve(texture_t* texture, int increment) {
	texture->ref.y += increment;
	texture->self.y += increment;
	texture->moved = MODIFIED_YES;
	texture_stats(texture);
}

void texture_click(app_t* app, texture_t* texture) {
	if (app->event.button.x >= texture->self.x && app->event.button.x <= texture->self.x + texture->self.w && \
			app->event.button.y >= texture->self.y && app->event.button.y <= texture->self.y + texture->self.h) {
		texture->function(app, texture);
	}
}

void texture_keys(app_t* app, texture_t* texture) {
	key_inputs_main(app);
	app->key = app->event.key.keysym.sym;
	switch (app->key) {
		case SDLK_LEFT:
			texture_move_hz(texture, -10);
			break;
		case SDLK_RIGHT:
			texture_move_hz(texture, 10);
			break;
		case SDLK_DOWN:
			texture_move_ve(texture, 10);
			break;
		case SDLK_UP:
			texture_move_ve(texture, -10);
			break;
		case SDLK_1:
			texture_toggle_flip(app, texture);
			break;
		case SDLK_2:
			texture_toggle_centre(texture);
			break;
		case SDLK_3:
			texture_scale(texture, -INCREMENT_SCALE_TEXTURE);
			break;
		case SDLK_4:
			texture_scale(texture, INCREMENT_SCALE_TEXTURE);
			break;
		case SDLK_5:
			texture->rotation -= 1.0;
			texture_stats(texture);
			break;
		case SDLK_6:
			texture->rotation += 1.0;
			texture_stats(texture);
			break;
		case SDLK_0:
			texture->rotation = 0.0;
			texture_stats(texture);
			break;
	}
}
