#ifndef __00__CUSTOM_TYPES_H
#define __00__CUSTOM_TYPES_H

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <windows.h>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

typedef struct app_ app_t;
typedef void (*function_app_t)(app_t*);
typedef struct texture_ texture_t;
typedef void (*function_texture_t)(app_t*, texture_t*);

typedef enum {
	BUTTON_CLOSE,
	BUTTON_TEST,
	BUTTON_GREEN,
	BUTTON_COUNT
} index_button;

typedef enum {
	CENTRE_TL,
	CENTRE_CT,
	CENTRE_TR,
	CENTRE_CR,
	CENTRE_BR,
	CENTRE_CB,
	CENTRE_BL,
	CENTRE_CL,
	CENTRE_CC,
	CENTRE_COUNT
} index_centre;

typedef enum {
	__100__PERCENT = 100000,
	BUFFER_STRING = 100,
	CENTRE_ORIGIN = 0,
	HALF = 2,
	INCREMENT_DOWN_TOO_FAR = -1,
	INCREMENT_ONE_DOWN = -1,
	INCREMENT_ONE_UP = 1,
	INCREMENT_SCALE_FONT = 100,
	INCREMENT_SCALE_TEXTURE = 1000,
	RADIUS_CROSS_HAIR = 10
} constants;

typedef enum {
	CONTEXT_MAIN,
	CONTEXT_FONT,
	CONTEXT_PIXEL,
	CONTEXT_INPUT,
	CONTEXT_TEXTURE,
	CONTEXT_TEXTURE_TEST,
	CONTEXT_COUNT
} index_context;

typedef enum {
	FONT_ELRONMONOSPACE,
	FONT_COUNT
} index_font;

typedef enum {
	FLIP_NONE,
	FLIP_HORIZONTAL,
	FLIP_VERTICAL,
	FLIP_COUNT
} index_flip;

typedef enum {
	MODIFIED_NO,
	MODIFIED_YES
} index_modified;

typedef enum {
	TEXTURE_TEST,
	TEXTURE_COUNT
} index_texture;

typedef struct button_ {
	function_app_t function;
	SDL_Rect self;
	SDL_Texture* texture;
} button_t;

typedef struct texture_ {
	SDL_Point centre;
	int centre_index;
	SDL_Color colour;
	char* file;
	int flip;
	int flip_index;
	function_texture_t function;
	int modified;
	int moved;
	SDL_Rect ref;
	float rotation;
	int scale_factor;
	SDL_Rect self;
	SDL_Surface* surface;
	SDL_Texture* texture;
} texture_t;

typedef struct font_ {
	TTF_Font* font;
	int size;
	char text[BUFFER_STRING];
	texture_t texture;
} font_t;

typedef struct app_ {
	button_t button[BUTTON_COUNT];
	int console_status;
	int context;
	int context_previous;
	SDL_Event event;
	int flip_options[FLIP_COUNT];
	int focused;
	font_t font[FONT_COUNT];
	char input[BUFFER_STRING];
	SDL_Keycode key;
	int quit;
	SDL_Renderer* renderer;
	texture_t texture[TEXTURE_COUNT];
	SDL_Window* window;
} app_t;

#endif // __OO__CUSTOM_TYPES_H
