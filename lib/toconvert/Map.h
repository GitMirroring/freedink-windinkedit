#ifndef _MAP_H_
#define _MAP_H_

#include "Globals.h"

class Map
{
public:
	int drawScreens();
	int placeSprite(int screen, int x, int y, bool stamp);
	int pickupSprite();
	Sprite* getSpriteClick(int &sprite_num);
	void updateMapPosition(int x, int y);
	void updateHoverPosition(int x, int y);
	void deleteScreen(int screen_num);
	void newScreen(int screen_num);
	void pasteScreen(int screen_num, Screen* source_screen, int midi_num, int indoor);
	void changeScreenProperties(int screen_num, const char* script, int midi_num, int indoor);
	void changeSpriteProperties(int screen_num, int sprite_num, Sprite* new_sprite, Sprite* old_sprite);
	void setVision(int new_vision);
	void loadMouseSprite(Sprite* sprite, int screen_num);
	void setMouseSprite(Sprite* sprite);
	Sprite* getMouseSprite() { return mouseSprite; }

	void undoAction();
	void redoAction();

	void placeTiles(int first_x_tile, int first_y_tile, int width, int height, 
					 TILEDATA tile_set[SCREEN_TILE_WIDTH * 2][SCREEN_TILE_HEIGHT * 2]);

	void trimSprite(struct rect trim);

	void screenshot(char* filename);

	void drawScreen(int my_screen);

	void toggleAutoUpdateMinimap();

	// io functions
	int open_dmod();
	int parse_dink_ini();
	int parse_dink_dat();
	int parse_map_dat(int screen_order[NUM_SCREENS]);
	int parse_hard_dat();
	int read_tile_bmps();

	int save_dmod();
	int save_dink_dat();
	int save_map_dat();
	int save_dink_ini();
	int save_hard_dat();

	int deallocate_sequences();
	int deallocate_map();
	int release_tile_bmps();

	// end io functions



	void lock_screen() {if (screen[screen_hover] != NULL) locked_screen = screen_hover;}
	void unlock_screen() {locked_screen = -1;}
};

#endif
