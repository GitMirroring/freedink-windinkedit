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
#include "windinkedit-screen.h"
#include "windinkedit-sprite.h"
#include "windinkedit-sequence.h"
class HardTileSelector;
class ImportMap;
class Undo;

#define WINDINKEDIT_TYPE_MAP		  (windinkedit_map_get_type ())
#define WINDINKEDIT_MAP(obj)		  (G_TYPE_CHECK_INSTANCE_CAST ((obj), WINDINKEDIT_TYPE_MAP, WindinkeditMap))
#define WINDINKEDIT_MAP_CLASS(klass)	  (G_TYPE_CHECK_CLASS_CAST ((klass), WINDINKEDIT_TYPE_MAP, WindinkeditMapClass))
#define WINDINKEDIT_IS_MAP(obj)	  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), WINDINKEDIT_TYPE_MAP))
#define WINDINKEDIT_IS_MAP_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), WINDINKEDIT_TYPE_MAP))
#define WINDINKEDIT_MAP_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), WINDINKEDIT_TYPE_MAP, WindinkeditMapClass))

  /* For circular includes */
  typedef struct _WindinkeditMap WindinkeditMap;
  typedef struct _WindinkeditMapClass WindinkeditMapClass;
  typedef struct _WindinkeditMapPrivate WindinkeditMapPrivate;
  
  struct _WindinkeditMap {
    GObject parent;

    gchar *dmod_path;	// pathname to dmod directory
    gchar *import_dmod_path;
    
    WindinkeditMinimap* minimap;
    
    int render_state;
    int screenMode;
    WindinkeditSprite* mouseSprite;
    
    ImportMap* import_map;
    WindinkeditScreen* screen[NUM_SCREENS];
    HardTileSelector* hard_tile_selector; /* sizeof = 2010564 */
    SpriteSelector sprite_selector;
    TileSelector tile_selector;
/* 	SpriteLibrary sprite_library; */
    Undo* undo_buffer;
    
    WindinkeditSequence* sequence[MAX_SEQUENCES];
    
    int midi_num[NUM_SCREENS];
    int indoor[NUM_SCREENS];
    bool miniupdated[NUM_SCREENS];
    
    // coordinates of window in relation to position on map
    struct rect window; // absolute (x,y) pos from screen#1(0,0)
    int window_width;
    int window_height;
    int cur_vision;
    
    /*< private >*/
    WindinkeditMapPrivate* _priv;
  };

  struct _WindinkeditMapClass {
    GObjectClass parent;
  };

  /* used by WINDINKEDIT_TYPE_MAP */
  GType windinkedit_map_get_type (void);


  /* API. */
  int windinkedit_map_drawScreens(WindinkeditMap *self);

  WindinkeditSprite* windinkedit_map_getMouseSprite(WindinkeditMap *self);
  void    windinkedit_map_loadMouseSprite(WindinkeditMap *self, WindinkeditSprite* sprite, int screen_num);
  void    windinkedit_map_setMouseSprite(WindinkeditMap *self, WindinkeditSprite* sprite);
  
  void windinkedit_map_placeTiles(WindinkeditMap *self, int first_x_tile, int first_y_tile, int width, int height, 
				  TILEDATA tile_set[SCREEN_TILE_WIDTH * 2][SCREEN_TILE_HEIGHT * 2]);

  void windinkedit_map_updateMapPosition(WindinkeditMap *self, int x, int y);
  void windinkedit_map_setVision(WindinkeditMap *self, int new_vision);

  int windinkedit_map_save_dmod(WindinkeditMap *self);

#ifdef __cplusplus
}
#endif

#endif

