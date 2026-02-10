#ifndef __02__BUTTON_H
#define __02__BUTTON_H

#include "__00__custom_types.h"

void refresh_buttons(app_t* app);
button_t button_init(SDL_Renderer* renderer, int w, int h, int x, int y, char* file_texture, function_app_t function);

#endif // __02__BUTTON_H
