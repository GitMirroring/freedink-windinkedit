#include "Minimap.h"

#include "SDL.h"
#include "SDL_image.h"
#include "SDL_port.h"
#include "rect.h"

#include "Colors.h"
#include "Common.h"
#include "Engine.h"
#include "Globals.h"
#include "Interface.h"
#include "Map.h"
#include "MainFrame.h"
#include "Screen.h"

Minimap::Minimap()
{
	SDL_Surface *tmp = SDL_CreateRGBSurface(SDL_SWSURFACE,
					       SCREEN_WIDTH, SCREEN_HEIGHT, 24,
					       0, 0, 0, 0);
	//image = SDL_DisplayFormat(tmp);
	image = NULL;
	free(tmp);
	mapSquareImage[0] = NULL;
	mapSquareImage[1] = NULL;
	mapSquareImage[2] = NULL;
	mapSquareImage[3] = NULL;

	grid_color = color_black;

	loadSurface();

	hover_x_screen = 0;
	hover_y_screen = 0;
}


Minimap::~Minimap()
{
	if (image != NULL)
	  SDL_FreeSurface(image);

	for (int i = 0; i < 4; i++)
	{
		if (mapSquareImage[i] != NULL)
			SDL_FreeSurface(mapSquareImage[i]);
	}
}

int Minimap::unloadSurface()
{
	if (image != NULL)
		SDL_FreeSurface(image);
	return true;
}

int Minimap::reloadSurface()
{
	loadSurface();
	render();
	return true;
}

// loads the 
int Minimap::loadSquare(const char *filename, int square_num)
{
	if (mapSquareImage[square_num] != NULL)
		return false;

	// load the map squares
	char bmp_file[PATH_MAX];

	SDL_Surface *tmp_surface = NULL;
	int error = 0;

	sprintf(bmp_file, "%sTiles/%s", (const char *)current_map->dmod_path.fn_str(), filename);
	if ((tmp_surface = IMG_Load(bmp_file)) == NULL)
	{
		// try loading from the dink dmod directory
		sprintf(bmp_file, "%sTiles/%s", (const char*)dink_path.fn_str(), filename);
		if ((tmp_surface = IMG_Load(bmp_file)) == NULL)
		  {
		    fprintf(stderr, "Cannot load tile %s\n", bmp_file);
		    error = 1;
		  }
	}
	mapSquareImage[square_num] = SDL_DisplayFormat(tmp_surface);
	SDL_FreeSurface(tmp_surface);

	if (error == 1)
	  return false;
	return true;
}

int Minimap::restoreSurfaces()
{
	drawMap();

	return true;
}

int Minimap::loadSurface()
{
	image = graphics_manager.allocateSurface(MINI_MAP_WIDTH, MINI_MAP_HEIGHT);

	loadSquare(SQUARE_EMPTY_NAME, SQUARE_EMPTY);
	loadSquare(SQUARE_USED_NAME, SQUARE_USED);
	loadSquare(SQUARE_MIDI_NAME, SQUARE_MIDI);
	loadSquare(SQUARE_INDOOR_NAME, SQUARE_INDOOR);

	// set color key to black
	Uint32 color_key = color_black;

	// now set the color key for source blitting
	SDL_SetColorKey(mapSquareImage[SQUARE_MIDI], SDL_SRCCOLORKEY, color_key);
	SDL_SetColorKey(mapSquareImage[SQUARE_INDOOR], SDL_SRCCOLORKEY, color_key);

	drawSquares();

	return true;
}

// draws the entire minimap
int Minimap::drawMap()
{
	struct rect src_rect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
	struct rect dst_rect;

	dst_rect.top = 0;
	dst_rect.bottom = SQUARE_HEIGHT;

	int cur_screen = 0;
	// UNUSED: char buffer[50];

	// make clip box for use when rendering each screen
	struct rect clip_box = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};

// TODO:
//	mainWnd->m_wndStatusBar.SetRange(1,768);
	printf("TODO: Minimap::drawMap(): statusbar.SetRange(1,768)\n");

	for (int y = 0; y < MAP_ROWS; y++)
	{
		SDL_PumpEvents();
		Uint8 *keystate = SDL_GetKeyState(NULL);
		if (keystate[KEY_ESC])
			return true;

		dst_rect.left = 0;
		dst_rect.right = SQUARE_WIDTH;
		for (int x = 0; x < MAP_COLUMNS; x++, cur_screen++)
		{
			// UNUSED: int temp = double(double(double(cur_screen) / (MAP_ROWS * MAP_COLUMNS)) * 100);

			//skip if it doesn't need to be updated and if the option is enabled
			if (!current_map->miniupdated[cur_screen] || !fast_minimap_update)
			{
				// fills the back buffer with black
				if (current_map->screen[cur_screen] != NULL)
				{
					fill_rect(lpddsback, &src_rect, grid_color);
					current_map->screen[cur_screen]->drawTiles(0, 0, lpddsback);
					current_map->screen[cur_screen]->drawSprites(0, 0, clip_box, lpddsback);
					// TODO: resize!
					Blt(image, &dst_rect, lpddsback, &src_rect);
	
					// show progress is active
					if (show_minimap_progress)
					{
						Blt(lpddsback, NULL, current_map->minimap->image, NULL);
						//Blt(lpddsprimary, &mapRect, lpddsback, NULL);
						// TODO: only update &mapRect
						SDL_Flip(lpddsback);
					}
				}
				else
				{
					fill_rect(image, &dst_rect, grid_color);
				}

				current_map->miniupdated[cur_screen] = true;
			}
			dst_rect.left += SQUARE_WIDTH;
			dst_rect.right += SQUARE_WIDTH;

//			mainWnd->m_wndStatusBar.OnProgress(cur_screen);
			printf("TODO: Minimap::drawMap(): statusbar.onprogress(%d)\n", cur_screen);
		}
		dst_rect.top += SQUARE_HEIGHT;
		dst_rect.bottom += SQUARE_HEIGHT;
	}
//	mainWnd->SetStatusText(wxT("Finished Minimap Detailing"));
	printf("TODO: Minimap::drawMap(): statusbar.onprogress(%s)\n", "Finished Minimap Detailing");
	return 1;
}

// draws purple or red tile on minimap for target screen
int Minimap::renderMapSquare(int cur_screen)
{
	int x_square = cur_screen % MAP_COLUMNS;
	int y_square = cur_screen / MAP_COLUMNS;

	struct rect dest = {0, 0, SQUARE_WIDTH, 0};
	dest.left = x_square * SQUARE_WIDTH;
	dest.top = y_square * SQUARE_HEIGHT;
	dest.right = dest.left + SQUARE_WIDTH;
	dest.bottom = dest.top + SQUARE_HEIGHT;

	// draw blank screen tile
	if (current_map->screen[cur_screen] == NULL)
	{
		Blt(image, &dest, mapSquareImage[SQUARE_EMPTY], NULL);
	}	
	else
	{
		// draw non-blank screen tile
		Blt(image, &dest, mapSquareImage[SQUARE_USED], NULL);
		if (current_map->midi_num[cur_screen] != 0)
			Blt(image, &dest, mapSquareImage[SQUARE_MIDI], NULL);
		if (current_map->indoor[cur_screen] == 1)
			Blt(image, &dest, mapSquareImage[SQUARE_INDOOR], NULL);
	}

	return true;
}

// draws purple and red tiles for entire minimap
int Minimap::drawSquares()
{
	struct rect dest = {0, 0, SQUARE_WIDTH, SQUARE_HEIGHT};
	int cur_screen = 0;

	for (int y = 0; y < MAP_ROWS; y++)
	{
		dest.right = SQUARE_WIDTH;
		dest.left = 0;
		for (int x = 0; x < MAP_COLUMNS; x++)
		{
			// draw blank screen tile
			if (current_map->screen[cur_screen] == NULL)
			{
				Blt(image, &dest, mapSquareImage[SQUARE_EMPTY], NULL);
			}
			// draw non-blank screen tile
			else
			{
				Blt(image, &dest, mapSquareImage[SQUARE_USED], NULL);
				if (current_map->midi_num[cur_screen] != 0)
					Blt(image, &dest, mapSquareImage[SQUARE_MIDI], NULL);
				if (current_map->indoor[cur_screen] == 1)
					Blt(image, &dest, mapSquareImage[SQUARE_INDOOR], NULL);
			}

			cur_screen++;

			dest.left += SQUARE_WIDTH;
			dest.right += SQUARE_WIDTH;
		}
		dest.bottom += SQUARE_HEIGHT;
		dest.top += SQUARE_HEIGHT;
	}

	return true;
}

// used when importing a screen from another map
int Minimap::renderImportMap(int screen_order[], int midi_num[], int indoor[])
{
	int cur_screen = 0;

	struct rect dest = {0, 0, SQUARE_WIDTH, SQUARE_HEIGHT};
	for (int y = 0; y < MAP_ROWS; y++)
	{
		dest.right = SQUARE_WIDTH;
		dest.left = 0;
		for (int x = 0; x < MAP_COLUMNS; x++)
		{
			if (screen_order[cur_screen] == 0)
			{
				Blt(image, &dest, mapSquareImage[SQUARE_EMPTY], NULL);
			}
			else
			{
				Blt(image, &dest, mapSquareImage[SQUARE_USED], NULL);
				if (midi_num[cur_screen] != 0)
					Blt(image, &dest, mapSquareImage[SQUARE_MIDI], NULL);
				if (indoor[cur_screen] == 1)
					Blt(image, &dest, mapSquareImage[SQUARE_INDOOR], NULL);

			}

			dest.left += SQUARE_WIDTH;
			dest.right += SQUARE_WIDTH;

			cur_screen++;
		}
		dest.bottom += SQUARE_HEIGHT;
		dest.top += SQUARE_HEIGHT;
	}

	return true;
}

// draws the minimap onto the screen
bool Minimap::render()
{
  BltStretch(lpddsback, NULL, image, NULL);
  drawGrid();
  
  return true;
}

// draws a box around the currently highlighted screen
int Minimap::drawGrid()
{
	struct rect dest = {int(x_scale * double(hover_x_screen)), int(y_scale * double(hover_y_screen)), 
		int(x_scale * double(hover_x_screen + 1)), int(y_scale * double(hover_y_screen + 1))};
	drawBox(dest, color_minimap_screen_selected, 1);

	return true;
}

void Minimap::updateHoverPosition(int x, int y)
{
	// displays screen coordinates of mouse pointer
	hover_x_screen = int(double(x) / x_scale);
	hover_y_screen = int(double(y) / y_scale);
	hover_screen = hover_y_screen * MAP_COLUMNS + hover_x_screen;
	mainWnd->updateMousePos(hover_screen + 1, 0, 0);
}

// calculates the x and y location of the screen
void Minimap::loadScreen()
{
	int x_location = hover_x_screen * (SCREEN_WIDTH + screen_gap) + SCREEN_WIDTH / 2 - (current_map->window_width / 2);
	int y_location = hover_y_screen * (SCREEN_HEIGHT + screen_gap) + SCREEN_HEIGHT / 2 - (current_map->window_height / 2);

	current_map->updateMapPosition(x_location, y_location);

	current_map->render_state = SHOW_SCREEN;
	Game_Main();
}

void Minimap::resizeScreen()
{
	x_scale = double(SQUARE_WIDTH) * double(current_map->window_width) / double(MINI_MAP_WIDTH);
	y_scale = double(SQUARE_HEIGHT) * double(current_map->window_height) / double(MINI_MAP_HEIGHT);
}
