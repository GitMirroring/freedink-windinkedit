#ifndef _COLORS_H_
#define _COLORS_H_

#include "SDL.h"
#include "rect.h"

// PROTOTYPES /////////////////////////////////////////////
typedef struct COLORREF
{
  unsigned char r;
  unsigned char g;
  unsigned char b;
} COLORREF;

int setColors();
unsigned int DDColorMatch(SDL_Surface * pdds, unsigned char r, unsigned char g, unsigned char b);

// COLORS

extern unsigned int color_black;
extern unsigned int color_white;
extern unsigned int color_red;
extern unsigned int color_green;
extern unsigned int color_blue;
extern unsigned int color_yellow;

extern unsigned int color_tile_grid;
extern unsigned int color_mouse_box;
extern unsigned int color_blank_screen_fill;
extern unsigned int color_tile_grid_in_boundary;
extern unsigned int color_tile_grid_out_boundary;
extern unsigned int color_map_screen_grid;
extern unsigned int color_minimap_screen_selected;
extern unsigned int color_screen_selected_box;
extern unsigned int color_sprite_info_text;
extern unsigned int color_sprite_hover_box;

extern unsigned int color_sprite_hardness;
extern unsigned int color_warp_sprite_hardness;
extern unsigned int color_normal_tile_hardness;
extern unsigned int color_low_tile_hardness;
extern unsigned int color_other_tile_hardness;

extern unsigned int color_polygon_fill_hardness;

extern unsigned int help_text_color;

extern int colorformat;

#endif

