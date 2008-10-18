#ifndef WINDINKEDIT_MAP_H
#define WINDINKEDIT_MAP_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <glib-object.h>
#include "Globals.h" /* NUM_SCREENS... */
#include "Structs.h" /* TILEDATA */
#include "TileSelector.h"
#include "SpriteSelector.h"
#include "windinkedit-minimap.h"
class HardTileSelector;
class Sprite;
class ImportMap;
class Screen;
class Undo;
class Sequence;

#define MAX_MAP_X (MAP_COLUMNS * (SCREEN_WIDTH + screen_gap) - screen_gap)
#define MAX_MAP_Y (MAP_ROWS * (SCREEN_HEIGHT + screen_gap) - screen_gap)


#define WINDINKEDIT_TYPE_MAP		  (windinkedit_map_get_type ())
#define WINDINKEDIT_MAP(obj)		  (G_TYPE_CHECK_INSTANCE_CAST ((obj), WINDINKEDIT_TYPE_MAP, WindinkeditMap))
#define WINDINKEDIT_MAP_CLASS(klass)	  (G_TYPE_CHECK_CLASS_CAST ((klass), WINDINKEDIT_TYPE_MAP, WindinkeditMapClass))
#define WINDINKEDIT_IS_MAP(obj)	  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), WINDINKEDIT_TYPE_MAP))
#define WINDINKEDIT_IS_MAP_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), WINDINKEDIT_TYPE_MAP))
#define WINDINKEDIT_MAP_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), WINDINKEDIT_TYPE_MAP, WindinkeditMapClass))

  /* For circular includes */
#ifndef __TYPEDEF_WINDINKEDIT_MAP__
#define __TYPEDEF_WINDINKEDIT_MAP__
  typedef struct _WindinkeditMap WindinkeditMap;
#endif
  typedef struct _WindinkeditMapClass WindinkeditMapClass;
  
  struct _WindinkeditMap {
    GObject parent;

    gchar *dmod_path;	// pathname to dmod directory
    gchar *import_dmod_path;
    
    /* 	DDBLTFX	blankscreen;	// used for drawing a blank screen */
    
    WindinkeditMinimap* minimap;
    
    int screen_hover, x_hover, y_hover;	// x and y coordinates of mouse in relation to current screen
    int screen_x_hover, screen_y_hover;	// gives the row and column of the screen
    int screen_x_offset, screen_y_offset;	// how many pixels off the upper left screen is offset
    Sprite* hover_sprite;
    int hover_sprite_num;
    struct rect screens_displayed;
    
    bool screenmatch;
    int render_state;
    int screenMode;
    Sprite* mouseSprite;
    // postponement between mouse click and sprite center
    int mouseSprite_dx;
    int mouseSprite_dy;
    
    ImportMap* import_map;


    Screen* screen[NUM_SCREENS];
    HardTileSelector* hard_tile_selector; /* sizeof = 2010564 */
    SpriteSelector sprite_selector;
    TileSelector tile_selector;
/* 	SpriteLibrary sprite_library; */
    Undo* undo_buffer;
    
    Sequence* sequence[MAX_SEQUENCES];
    
    int midi_num[NUM_SCREENS];
    int indoor[NUM_SCREENS];
    bool miniupdated[NUM_SCREENS];
    
    // coordinates of window in relation to position on map
    struct rect window; // absolute (x,y) pos from screen#1(0,0)
    int window_width;
    int window_height;
    int cur_vision;
    int cur_screen;
    

    //private:
    /* If != -1, 'locked_screen' is the screen where sprites will
       be placed (when stamping a new sprite or moving an existing
       one). Or at least that was the original intent, but due to
       the way keys events are repeted when 'shift' is left
       pressed, 'locked_screen' is always equal to the mouse hover
       screen, which defeats the point of this feature. It still
       cancels 'screen_match'.. */
    int locked_screen;
  };

  struct _WindinkeditMapClass {
    GObjectClass parent;
  };

  /* used by WINDINKEDIT_TYPE_MAP */
  GType windinkedit_map_get_type (void);

  /* API. */
  void windinkedit_map_rebuild_screen (WindinkeditMap *self);
  void windinkedit_map_mouse_move (WindinkeditMap *self, int x, int y);
  void windinkedit_map_resize (WindinkeditMap *self, int w, int h);
  void windinkedit_map_mouse_left_pressed (WindinkeditMap *self, int x, int y);

  int windinkedit_map_drawScreens(WindinkeditMap *self);
  int windinkedit_map_placeSprite(WindinkeditMap *self, int screen, int x, int y, int stamp_p);
  int windinkedit_map_pickupSprite(WindinkeditMap *self);
  Sprite* windinkedit_map_getSpriteClick(WindinkeditMap *self, int* psprite_num);
  void windinkedit_map_updateMapPosition(WindinkeditMap *self, int x, int y);
  void windinkedit_map_updateHoverPosition(WindinkeditMap *self, int x, int y);
  void windinkedit_map_deleteScreen(WindinkeditMap *self, int screen_num);
  void windinkedit_map_newScreen(WindinkeditMap *self, int screen_num);
  void windinkedit_map_pasteScreen(WindinkeditMap *self, int screen_num, Screen* source_screen, int midi_num, int indoor);
  void windinkedit_map_changeScreenProperties(WindinkeditMap *self, int screen_num, const char* script, int midi_num, int indoor);
  void windinkedit_map_changeSpriteProperties(WindinkeditMap *self, int screen_num, int sprite_num, Sprite* new_sprite, Sprite* old_sprite);
  void windinkedit_map_setVision(WindinkeditMap *self, int new_vision);
  void windinkedit_map_loadMouseSprite(WindinkeditMap *self, Sprite* sprite, int screen_num);
  void windinkedit_map_setMouseSprite(WindinkeditMap *self, Sprite* sprite);
  Sprite* windinkedit_map_getMouseSprite(WindinkeditMap *self);
  
  void windinkedit_map_undoAction(WindinkeditMap *self);
  void windinkedit_map_redoAction(WindinkeditMap *self);

  void windinkedit_map_placeTiles(WindinkeditMap *self, int first_x_tile, int first_y_tile, int width, int height, 
		  TILEDATA tile_set[SCREEN_TILE_WIDTH * 2][SCREEN_TILE_HEIGHT * 2]);

  void windinkedit_map_trimSprite(WindinkeditMap *self, struct rect trim);
  void windinkedit_map_screenshot(WindinkeditMap *self, char* filename);
  void windinkedit_map_drawScreen(WindinkeditMap *self, int my_screen);
  void windinkedit_map_toggleAutoUpdateMinimap(WindinkeditMap *self);


  // io functions
  int windinkedit_map_open_dmod(WindinkeditMap *self);
  int windinkedit_map_parse_dink_ini(WindinkeditMap *self);
  int windinkedit_map_parse_dink_dat(WindinkeditMap *self);
  int windinkedit_map_parse_map_dat(WindinkeditMap *self, int *screen_order);
  int windinkedit_map_parse_hard_dat(WindinkeditMap *self);
  int windinkedit_map_read_tile_bmps(WindinkeditMap *self);

  int windinkedit_map_save_dmod(WindinkeditMap *self);
  int windinkedit_map_save_dink_dat(WindinkeditMap *self);
  int windinkedit_map_save_map_dat(WindinkeditMap *self);
  int windinkedit_map_save_dink_ini(WindinkeditMap *self);
  int windinkedit_map_save_hard_dat(WindinkeditMap *self);
  
  int windinkedit_map_deallocate_sequences(WindinkeditMap *self);
  int windinkedit_map_deallocate_map(WindinkeditMap *self);
  int windinkedit_map_release_tile_bmps(WindinkeditMap *self);
  // end io functions
  
  void windinkedit_map_lock_screen(WindinkeditMap *self);
  void windinkedit_map_unlock_screen(WindinkeditMap *self);


#ifdef __cplusplus
}
#endif

#endif

