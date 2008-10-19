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
  int windinkedit_map_drawScreens(WindinkeditMap *self);

  Sprite* windinkedit_map_getMouseSprite(WindinkeditMap *self);
  void    windinkedit_map_loadMouseSprite(WindinkeditMap *self, Sprite* sprite, int screen_num);
  void    windinkedit_map_setMouseSprite(WindinkeditMap *self, Sprite* sprite);
  
  void windinkedit_map_placeTiles(WindinkeditMap *self, int first_x_tile, int first_y_tile, int width, int height, 
				  TILEDATA tile_set[SCREEN_TILE_WIDTH * 2][SCREEN_TILE_HEIGHT * 2]);

  void windinkedit_map_updateMapPosition(WindinkeditMap *self, int x, int y);
  void windinkedit_map_setVision(WindinkeditMap *self, int new_vision);

  int windinkedit_map_save_dmod(WindinkeditMap *self);

#ifdef __cplusplus
}
#endif

#endif

