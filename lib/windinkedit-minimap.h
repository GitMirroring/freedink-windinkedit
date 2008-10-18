#ifndef WINDINKEDIT_MINIMAP_H
#define WINDINKEDIT_MINIMAP_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <glib-object.h>
#include "SDL.h"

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


#define WINDINKEDIT_TYPE_MINIMAP         (windinkedit_minimap_get_type ())
#define WINDINKEDIT_MINIMAP(obj)         (G_TYPE_CHECK_INSTANCE_CAST ((obj), WINDINKEDIT_TYPE_MINIMAP, WindinkeditMinimap))
#define WINDINKEDIT_MINIMAP_CLASS(klass) (G_TYPE_CHECK_CLASS_CAST ((klass), WINDINKEDIT_TYPE_MINIMAP, WindinkeditMinimapClass))
#define WINDINKEDIT_IS_MINIMAP(obj)	    (G_TYPE_CHECK_INSTANCE_TYPE ((obj), WINDINKEDIT_TYPE_MINIMAP))
#define WINDINKEDIT_IS_MINIMAP_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), WINDINKEDIT_TYPE_MINIMAP))
#define WINDINKEDIT_MINIMAP_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), WINDINKEDIT_TYPE_MINIMAP, WindinkeditMinimapClass))

  /* For circular includes */
#ifndef __TYPEDEF_WINDINKEDIT_MAP__
#define __TYPEDEF_WINDINKEDIT_MAP__
  typedef struct _WindinkeditMap WindinkeditMap;
#endif

  typedef struct _WindinkeditMinimap WindinkeditMinimap;
  typedef struct _WindinkeditMinimapClass WindinkeditMinimapClass;
  
  struct _WindinkeditMinimap {
    GObject parent;

    SDL_Surface* image;
    int hover_screen;
    SDL_Surface* mapSquareImage[4];

    //private:
    Uint32 grid_color;
    int hover_x_screen, hover_y_screen;
    double x_scale, y_scale;
    WindinkeditMap *map;
  };

  struct _WindinkeditMinimapClass {
    GObjectClass parent;
  };

  /* used by WINDINKEDIT_TYPE_MINIMAP */
  GType windinkedit_minimap_get_type (void);


  /* API. */
  void windinkedit_minimap_rebuild_screen (WindinkeditMinimap *self);
  int  windinkedit_minimap_drawSquares(WindinkeditMinimap *self);
  int  windinkedit_minimap_drawMap(WindinkeditMinimap *self);
  int  windinkedit_minimap_renderMapSquare(WindinkeditMinimap *self, int cur_screen);
  int  windinkedit_minimap_renderImportMap(WindinkeditMinimap *self, int screen_order[], int midi_num[], int indoor[]);
  bool windinkedit_minimap_render(WindinkeditMinimap *self);
  int  windinkedit_minimap_drawGrid(WindinkeditMinimap *self);
  
  int  windinkedit_minimap_loadSquare(WindinkeditMinimap *self, const char *filename, int square_num);
  void windinkedit_minimap_loadScreen(WindinkeditMinimap *self);
  int  windinkedit_minimap_restoreSurfaces(WindinkeditMinimap *self);
  
  int  windinkedit_minimap_loadSurface(WindinkeditMinimap *self);
  int  windinkedit_minimap_unloadSurface(WindinkeditMinimap *self);
  int  windinkedit_minimap_reloadSurface(WindinkeditMinimap *self);
  void windinkedit_minimap_updateHoverPosition(WindinkeditMinimap *self, int x, int y);
  int  windinkedit_minimap_getScreen(WindinkeditMinimap *self);

  void windinkedit_minimap_resizeScreen(WindinkeditMinimap *self);
  
#ifdef __cplusplus
}
#endif

#endif
