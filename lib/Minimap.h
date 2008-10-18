#ifndef _MINIMAP_H_
#define _MINIMAP_H_

#include "SDL.h"

#ifndef __TYPEDEF_WINDINKEDIT_MAP__
#define __TYPEDEF_WINDINKEDIT_MAP__
  typedef struct _WindinkeditMap WindinkeditMap;
#endif

#define MINI_MAP_WIDTH		SQUARE_WIDTH * MAP_COLUMNS
#define MINI_MAP_HEIGHT		SQUARE_HEIGHT * MAP_ROWS


#define SQUARE_EMPTY_NAME	"S06.bmp"
#define SQUARE_EMPTY		0
#define SQUARE_USED_NAME	"S07.bmp"
#define SQUARE_USED			1
#define SQUARE_MIDI_NAME	"S12.bmp"
#define SQUARE_MIDI			2
#define SQUARE_INDOOR_NAME	"S13.bmp"
#define SQUARE_INDOOR		3

class Minimap
{
public:
	Minimap(WindinkeditMap *map);
	~Minimap();

	int drawSquares();
	int drawMap();
	int renderMapSquare(int cur_screen);
	int renderImportMap(int screen_order[], int midi_num[], int indoor[]);
	bool render();
	int drawGrid();

	int loadSquare(const char *filename, int square_num);
	void loadScreen();
	int restoreSurfaces();

	int loadSurface();
	int unloadSurface();
	int reloadSurface();
	void updateHoverPosition(int x, int y);
	int getScreen() {return hover_screen;}
	
	void resizeScreen();

	SDL_Surface* image;
	int hover_screen;

	SDL_Surface* mapSquareImage[4];
private:

	Uint32 grid_color;
	int hover_x_screen, hover_y_screen;
	double x_scale, y_scale;
	WindinkeditMap *map;
};

#endif
