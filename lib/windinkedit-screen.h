#ifndef WINDINKEDIT_SCREEN_H
#define WINDINKEDIT_SCREEN_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <glib-object.h>
#include "windinkedit-sprite.h"
#include "Globals.h"
#include "Structs.h"

#define WINDINKEDIT_TYPE_SCREEN         (windinkedit_screen_get_type ())
#define WINDINKEDIT_SCREEN(obj)         (G_TYPE_CHECK_INSTANCE_CAST ((obj), WINDINKEDIT_TYPE_SCREEN, WindinkeditScreen))
#define WINDINKEDIT_SCREEN_CLASS(klass) (G_TYPE_CHECK_CLASS_CAST ((klass), WINDINKEDIT_TYPE_SCREEN, WindinkeditScreenClass))
#define WINDINKEDIT_IS_SCREEN(obj)	    (G_TYPE_CHECK_INSTANCE_TYPE ((obj), WINDINKEDIT_TYPE_SCREEN))
#define WINDINKEDIT_IS_SCREEN_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), WINDINKEDIT_TYPE_SCREEN))
#define WINDINKEDIT_SCREEN_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), WINDINKEDIT_TYPE_SCREEN, WindinkeditScreenClass))

  typedef struct _WindinkeditScreen WindinkeditScreen;
  typedef struct _WindinkeditScreenClass WindinkeditScreenClass;
  typedef struct _WindinkeditScreenPrivate WindinkeditScreenPrivate;
  
  struct _WindinkeditScreen {
    GObject parent;
    TILEDATA tiles[SCREEN_TILE_HEIGHT][SCREEN_TILE_WIDTH];
    WindinkeditSprite* sprite[MAX_SPRITES];
    char script[BASE_SCRIPT_MAX_LENGTH];
  };

  struct _WindinkeditScreenClass {
    GObjectClass parent;
  };


  /* used by WINDINKEDIT_TYPE_SCREEN */
  GType windinkedit_screen_get_type(void);

  WindinkeditScreen* windinkedit_screen_copy(WindinkeditScreen* self);
  WindinkeditSprite* windinkedit_screen_getSprite(WindinkeditScreen* self, int x, int y, int* psprite_num);
  int windinkedit_screen_addSprite(WindinkeditScreen* self, int sprite_num, WindinkeditSprite *new_sprite);
  void windinkedit_screen_removeSprite(WindinkeditScreen* self, int sprite_num);
  int windinkedit_screen_findFirstAvailableSpriteSlot(WindinkeditScreen* self);
  int windinkedit_screen_drawTiles(WindinkeditScreen* self, int x_offset, int y_offset, SDL_Surface* &surface);
  int windinkedit_screen_drawSprites(WindinkeditScreen* self, int x_offset, int y_offset, struct rect &clip_rect, SDL_Surface* &surface);
  int windinkedit_screen_drawHardTiles(WindinkeditScreen* self, int x_offset, int y_offset);
  int windinkedit_screen_drawHardSprites(WindinkeditScreen* self, int x_offset, int y_offset, struct rect &clip_rect);

#ifdef __cplusplus
}
#endif

#endif
