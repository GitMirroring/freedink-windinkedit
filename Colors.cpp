#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif


#include "Colors.h"
#include "Globals.h"

#include "Engine.h"

unsigned int color_black;
unsigned int color_white;
unsigned int color_red;
unsigned int color_green;
unsigned int color_blue;
unsigned int color_yellow;

unsigned int color_tile_grid;
unsigned int color_mouse_box;
unsigned int color_blank_screen_fill;
unsigned int color_tile_grid_in_boundary;
unsigned int color_tile_grid_out_boundary;
unsigned int color_map_screen_grid;
unsigned int color_minimap_screen_selected;
unsigned int color_screen_selected_box;
unsigned int color_sprite_info_text;
unsigned int color_sprite_hover_box;

unsigned int color_sprite_hardness;
unsigned int color_warp_sprite_hardness;
unsigned int color_normal_tile_hardness;
unsigned int color_low_tile_hardness;
unsigned int color_other_tile_hardness;

unsigned int color_polygon_fill_hardness;

unsigned int help_text_color;

int colorformat;

int setColors()
{
  color_black                   = DDColorMatch(lpddsback,   0,   0,   0);
  color_white                   = DDColorMatch(lpddsback, 255, 255, 255);
  color_red                     = DDColorMatch(lpddsback, 255,   0,   0);
  color_green                   = DDColorMatch(lpddsback,   0, 255,   0);
  color_blue                    = DDColorMatch(lpddsback,   0,   0, 255);
  color_yellow                  = DDColorMatch(lpddsback, 255, 255,   0);

  color_tile_grid               = DDColorMatch(lpddsback, 255, 200,   0);
  color_mouse_box               = DDColorMatch(lpddsback, 255, 255, 255);
  color_blank_screen_fill       = DDColorMatch(lpddsback,   0,   0,   0);
  color_tile_grid_in_boundary   = DDColorMatch(lpddsback,   0, 255,   0);
  color_tile_grid_out_boundary  = DDColorMatch(lpddsback,   0,   0, 255);
  color_map_screen_grid         = DDColorMatch(lpddsback,   0,   0, 220);
  color_minimap_screen_selected = DDColorMatch(lpddsback, 255,   0,   0);
  color_screen_selected_box     = DDColorMatch(lpddsback,   0, 255,   0);
  color_sprite_info_text        = DDColorMatch(lpddsback, 255,   0,   0);
  color_sprite_hover_box        = DDColorMatch(lpddsback,   0, 255,   0);
  color_sprite_hardness         = DDColorMatch(lpddsback, 170, 170, 170);
  color_warp_sprite_hardness    = DDColorMatch(lpddsback, 255,   0,   0);
  color_normal_tile_hardness    = DDColorMatch(lpddsback, 220, 220, 170);
  color_low_tile_hardness       = DDColorMatch(lpddsback,   0, 220, 220);
  color_other_tile_hardness     = DDColorMatch(lpddsback, 255,   0, 255);
  color_polygon_fill_hardness   = DDColorMatch(lpddsback, 255,   0,   0);

  help_text_color               = color_yellow;

  return true;
}

//-----------------------------------------------------------------------------
// Name: DDColorMatch()
// Desc: Convert a RGB color to a pysical color.
//-----------------------------------------------------------------------------
unsigned int DDColorMatch(SDL_Surface *pdds, unsigned char r, unsigned char g, unsigned char b)
{
  return SDL_MapRGB(pdds->format, r, g, b);
}
