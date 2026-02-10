#ifndef __14__TEXTURE_H
#define __14__TEXTURE_H

#include "__00__custom_types.h"
#include "__07__key_inputs.h"

void texture_refresh(app_t* app, texture_t* texture);
void textures_refresh(app_t* app);
void texture_scale(texture_t* texture, int scale);
void texture_toggle_flip(app_t* app, texture_t* texture);
void texture_click(app_t* app, texture_t* texture);
void texture_keys(app_t* app, texture_t* texture);

#endif // __14__TEXTURE_H
