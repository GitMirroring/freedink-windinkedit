#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
// INCLUDES ///////////////////////////////////////////////



//#include "WinDinkeditView.h"
#include "MainFrm.h"

#include "SDL.h"
#include "rect.h"  // include directdraw

#include "Globals.h"
#include "Engine.h"
#include "Sequence.h"
#include "Minimap.h"
#include "Screen.h"
#include "GraphicsManager.h"

#include "Map.h"
#include "SpriteSelector.h"
#include "SpriteEditor.h"
#include "TileSelector.h"
#include "Colors.h"
#include "ImportMap.h"
#include "Interface.h"
#include "Structs.h"
#include "Common.h"

// DEFINES ////////////////////////////////////////////////

// MACROS /////////////////////////////////////////////////

//#define ABS	(var) ((var < 0) ? (var) : (-var))

// TYPES //////////////////////////////////////////////////

// PROTOTYPES /////////////////////////////////////////////

// GLOBALS ////////////////////////////////////////////////

//DDBLTFX			screen_grid_fill;	// used to fill backbuffer

bool draw_box = false;

int mouse_x_position, mouse_y_position;
int mouse_x_origin, mouse_y_origin;

// FUNCTIONS //////////////////////////////////////////////


int Game_Init()
{
	// read the WDE ini file
	readWDEIni();
	
	setColors();

	// TODO: clean-up memory in case we're loading another D-Mod

// 	spriteeditor = new SpriteEditor();

// (Interface.cpp)
// 	initializeInput();

//	if (auto_save_time)
//		SetTimer(mainWnd->GetSafeHwnd(), TIMER_AUTO_SAVE, auto_save_time * 60000, NULL);

	return /*TRUE*/1;
}


// resizes backbuffer whenever window size is changed
int resize_map_window(int new_width, int new_height)
{
	need_resizing = false;

	// first delete the secondary surface and clipper
	if (lpddsback != NULL)
		{
			SDL_FreeSurface(lpddsback);
			lpddsback = NULL;
		}
	// set dimensions of the new bitmap surface
	lpddsprimary = SDL_SetVideoMode(new_width, new_height, 0, SDL_SWSURFACE);
	// TODO: deal with OOM


	// reset the map position, only right and bottom side change
	current_map->window_width = new_width;
	current_map->window_height = new_height;
	current_map->updateMapPosition(current_map->window.left, current_map->window.top);

// 	current_map->sprite_selector.resizeScreen();
// 	current_map->hard_tile_selector.resizeScreen();
	current_map->minimap->resizeScreen();

	return /*TRUE*/1;
}
///////////////////////////////////////////////////////////

void Game_Shutdown()
{
	graphics_manager.empty();

	// release the secondary surface
	if (lpddsback != NULL)
	{
		SDL_FreeSurface(lpddsback);
		lpddsback = NULL;
	}

	// release the hidden surface
	if (lpddshidden != NULL)
	{
		SDL_FreeSurface(lpddshidden);
		lpddshidden = NULL;
	}

	// write the WDE ini file
//	writeWDEIni();
}

///////////////////////////////////////////////////////////

int Game_Main(void)
{
	// if a dmod isn't open or the screen doesn't have focus don't do anything
	if (!current_map)
		return false;

	// check if back buffer needs to be resized
	if (need_resizing)
	{
		int new_width = mapRect.right - mapRect.left;
		int new_height = mapRect.bottom - mapRect.top;
	
		//if the window is too small to resize the back buffer
		//return out of the main so nothing draws. Otherwise
		//the program will crash.
		if (new_width <= 1 || new_height <= 1)
			return false;

		// make sure it needs resizing first
		if (new_width != current_map->window_width || new_height != current_map->window_height)
		{
			// now resize the map
			resize_map_window(new_width, new_height);
		}
	}

	// draw the main screen
	if (current_map->render_state == SHOW_SCREEN)
	{
		// fills the back buffer with black
		SDL_FillRect(lpddsback, NULL, color_map_screen_grid);
		
		// draw the screen(s)
		current_map->drawScreens();

		if (current_map->screenMode == TILE_MODE)
		{
			if (draw_box)
			{
				// ???
				//struct rect dest = {mouse_x_origin, mouse_y_origin, mouse_x_position, mouse_y_position};
				//(dest, color_mouse_box, 1);
			}
			else
			{
// 				current_map->tile_selector.renderScreenTileHover(mouse_x_position, mouse_y_position);
			}
//  			current_map->tile_selector.screenRender();

			ScreenText("Press F12 to Toggle this text, and F5 to change it's color.", 90);
			ScreenText("Press 'R' for Sprite mode, 'T' for Tile Mode, and 'H' for Hardness Mode", 70);
			ScreenText("Click to Select a tile (click and drag for multiple tiles).", 50);
			ScreenText("Press 'C' to copy tiles, and press 'S' to stamp the tiles", 30);
			
			
		}
		else if (current_map->screenMode == HARDBOX_MODE)
		{
			if (draw_box)
			{
				struct rect dest = {mouse_x_origin, mouse_y_origin, mouse_x_position, mouse_y_position};
				(dest, color_mouse_box, 1);
			} else 
			{
// 				current_map->hard_tile_selector.renderScreenTileHover(mouse_x_position, mouse_y_position);
			}
// 			current_map->hard_tile_selector.screenRender();
		
			ScreenText("Press F12 to Toggle this text, and F5 to change it's color.", 90);
			ScreenText("Press 'R' for Sprite mode, 'T' for Tile Mode, and 'H' for Hardness Mode.", 70);
			ScreenText("Click to Select a tile. Press 'C' to copy tiles,",50);
			ScreenText("press 'Q' to edit the copied hardness, and press 'S' to stamp the tiles.", 30);
			
		} else {
			ScreenText("Press F12 to Toggle this text, and F5 to change it's color.", 110);
			ScreenText("Press 'R' for Sprite mode, 'T' for Tile Mode, and 'H' for Hardness Mode", 90);
			ScreenText("Click a sprite to pick it up. Right click to view it's properties.", 70);
			ScreenText("Right click a map square to view it's details.", 50);
			ScreenText("Press 'M' for screen match, space bar for hardness view, and 'I' for info", 30);
		}
	}
	// check if minimap needs to be shown
	else if (current_map->render_state == SHOW_MINIMAP)
	{
		// draw a box around the selected tile
		current_map->minimap->render();

		ScreenText("Press F12 to Toggle this text, and F5 to change it's color.", 70);
		ScreenText("Press Spacebar to detail minimap. Click a square to view it.", 50);
		ScreenText("Right click on any map square to select it's details.", 30);
	}
	// check if sprite selector should be shown
	else if (current_map->render_state == SHOW_SPRITE_SELECTOR)
	{
		// fills the back buffer with black
		SDL_FillRect(lpddsback, NULL, color_map_screen_grid);
// 		current_map->sprite_selector.render();
// 		current_map->sprite_selector.drawGrid(mouse_x_position, mouse_y_position);
	}
	// check if tile selector should be shown
	else if (current_map->render_state == SHOW_TILE_SELECTOR)
	{
		// fills the back buffer with black
		SDL_FillRect(lpddsback, NULL, color_map_screen_grid);
// 		current_map->tile_selector.render();

		if (draw_box)
		{
			struct rect dest = {mouse_x_origin, mouse_y_origin, mouse_x_position, mouse_y_position};
			drawBox(dest, color_mouse_box, 1);
		}
		else
		{
// 			current_map->tile_selector.renderTileHover(mouse_x_position, mouse_y_position);
		}
	}
	// check if sprite selector should be shown
	else if (current_map->render_state == SHOW_HARD_TILE_SELECTOR)
	{
		// fills the back buffer with black
		SDL_FillRect(lpddsback, NULL, color_map_screen_grid);
// 		current_map->hard_tile_selector.render();
// 		current_map->hard_tile_selector.drawGrid(mouse_x_position, mouse_y_position);
	}
	else if (current_map->render_state == SHOW_SCREEN_IMPORTER)
	{
		current_map->import_map->render();
	}
	else if (current_map->render_state == SHOW_TILE_HARDNESS_EDITOR)
	{
		// fills the back buffer with black
		SDL_FillRect(lpddsback, NULL, color_map_screen_grid);
// 		current_map->hard_tile_selector.displayEditor(mouse_x_position, mouse_y_position);

		ScreenText("Press F12 to Toggle this text, and F5 to change it's color.", 70);
		ScreenText("Click a hard box to change the hardness.", 50);
		ScreenText("Hold Control for low hardness, and Shift for unknown hardness.", 30);
	}
	else if (current_map->render_state == SHOW_SPRITE_HARDNESS_EDITOR)
	{
		if (!draw_box)
		{
			// fills the back buffer with black
			SDL_FillRect(lpddsback, NULL, color_map_screen_grid);
// 			spriteeditor->DrawSprite();
// 			spriteeditor->DrawHardness();
		}

		ScreenText("Press F12 to Toggle this text, and F5 to change it's color.", 70);
		ScreenText("Click and drag to change the hard box. Right click to change the Depth Que", 50);
		ScreenText("Press Escape to exit.", 30);

	}

// HRESULT hr = lpddsprimary->Blt(&mapRect, lpddsback, NULL, DDBLT_WAIT, 0);

	graphics_manager.checkMemory();

	return true;
}
