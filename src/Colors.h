#ifndef _COLORS_H_
#define _COLORS_H_

#include "SDL.h"
#include "rect.h"

// PROTOTYPES /////////////////////////////////////////////
typedef struct COLORREF
{
  Uint8 r;
  Uint8 g;
  Uint8 b;
} COLORREF;

int setColors();
Uint32 DDColorMatch(SDL_Surface * pdds, Uint8 r, Uint8 g, Uint8 b);

// COLORS

extern Uint32 color_black;
extern Uint32 color_white;
extern Uint32 color_red;
extern Uint32 color_green;
extern Uint32 color_blue;
extern Uint32 color_yellow;

extern Uint32 color_tile_grid;
extern Uint32 color_mouse_box;
extern Uint32 color_blank_screen_fill;
extern Uint32 color_tile_grid_in_boundary;
extern Uint32 color_tile_grid_out_boundary;
extern Uint32 color_map_screen_grid;
extern Uint32 color_minimap_screen_selected;
extern Uint32 color_screen_selected_box;
extern Uint32 color_sprite_info_text;
extern Uint32 color_sprite_hover_box;

extern Uint32 color_sprite_hardness;
extern Uint32 color_warp_sprite_hardness;
extern Uint32 color_normal_tile_hardness;
extern Uint32 color_low_tile_hardness;
extern Uint32 color_other_tile_hardness;

extern Uint32 color_polygon_fill_hardness;

extern Uint32 help_text_color;

extern int colorformat;

#endif

