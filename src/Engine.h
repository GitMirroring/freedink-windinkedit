#ifndef _ENGINE_H_
#define _ENGINE_H_

#include "rect.h"
class SpriteSelector;
class TileSelector;

extern bool draw_box;
extern int mouse_x_position, mouse_y_position;
extern int mouse_x_origin, mouse_y_origin;

int Game_Init();
void Game_Shutdown();
int Game_Main();

int resize_map_window(int new_width, int new_height);

#endif
