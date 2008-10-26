#ifndef _WINDINKEDIT_TILE_H_
#define _WINDINKEDIT_TILE_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <glib-object.h>

#include "SDL.h"
#include "rect.h"
#include "Globals.h"


#define WINDINKEDIT_TYPE_TILE         (windinkedit_tile_get_type ())
#define WINDINKEDIT_TILE(obj)         (G_TYPE_CHECK_INSTANCE_CAST ((obj), WINDINKEDIT_TYPE_TILE, WindinkeditTile))
#define WINDINKEDIT_TILE_CLASS(klass) (G_TYPE_CHECK_CLASS_CAST ((klass), WINDINKEDIT_TYPE_TILE, WindinkeditTileClass))
#define WINDINKEDIT_IS_TILE(obj)	    (G_TYPE_CHECK_INSTANCE_TYPE ((obj), WINDINKEDIT_TYPE_TILE))
#define WINDINKEDIT_IS_TILE_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), WINDINKEDIT_TYPE_TILE))
#define WINDINKEDIT_TILE_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), WINDINKEDIT_TYPE_TILE, WindinkeditTileClass))

  typedef struct _WindinkeditTile WindinkeditTile;
  typedef struct _WindinkeditTileClass WindinkeditTileClass;
  typedef struct _WindinkeditTilePrivate WindinkeditTilePrivate;
  

  struct GRAPHICQUE;

  struct _WindinkeditTile {
    GObject parent;

    // stores the tile hardness id that is associated with each square
    int tile_hardness[SCREEN_TILE_HEIGHT][SCREEN_TILE_WIDTH];
    
    /*< private >*/
    WindinkeditTilePrivate* _priv;
  };

  struct _WindinkeditTileClass {
    GObjectClass parent;
  };


  /* used by WINDINKEDIT_TYPE_TILE */
  GType windinkedit_tile_get_type(void);

  int windinkedit_tile_loadSurface(WindinkeditTile* self);
  int windinkedit_tile_render(WindinkeditTile* self, struct rect dest_rect, int tileX, int tileY, SDL_Surface* &surface);
  int windinkedit_tile_renderAll(WindinkeditTile* self, int x, int y, int width, int height);

#ifdef __cplusplus
}
#endif

#endif
