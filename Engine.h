#ifndef _ENGINE_H_
#define _ENGINE_H_

#include "SDL.h"
#include "rect.h"

// PROTOTYPES /////////////////////////////////////////////

int Game_Init();
void Game_Shutdown();
int Game_Main();

int resize_map_window(int new_width, int new_height);

// vars

class SpriteSelector;
class TileSelector;

/* extern DDBLTFX ddbltfx;	// used to fill backbuffer */

extern bool draw_box;
extern int mouse_x_position, mouse_y_position;
extern int mouse_x_origin, mouse_y_origin;

#endif
