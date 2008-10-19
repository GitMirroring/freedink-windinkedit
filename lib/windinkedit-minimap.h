#ifndef WINDINKEDIT_MINIMAP_H
#define WINDINKEDIT_MINIMAP_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <glib-object.h>
#include "SDL.h"

#define WINDINKEDIT_TYPE_MINIMAP         (windinkedit_minimap_get_type ())
#define WINDINKEDIT_MINIMAP(obj)         (G_TYPE_CHECK_INSTANCE_CAST ((obj), WINDINKEDIT_TYPE_MINIMAP, WindinkeditMinimap))
#define WINDINKEDIT_MINIMAP_CLASS(klass) (G_TYPE_CHECK_CLASS_CAST ((klass), WINDINKEDIT_TYPE_MINIMAP, WindinkeditMinimapClass))
#define WINDINKEDIT_IS_MINIMAP(obj)	    (G_TYPE_CHECK_INSTANCE_TYPE ((obj), WINDINKEDIT_TYPE_MINIMAP))
#define WINDINKEDIT_IS_MINIMAP_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), WINDINKEDIT_TYPE_MINIMAP))
#define WINDINKEDIT_MINIMAP_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), WINDINKEDIT_TYPE_MINIMAP, WindinkeditMinimapClass))

  typedef struct _WindinkeditMinimap WindinkeditMinimap;
  typedef struct _WindinkeditMinimapClass WindinkeditMinimapClass;
  typedef struct _WindinkeditMinimapPrivate WindinkeditMinimapPrivate;
  
  struct _WindinkeditMinimap {
    GObject parent;
    SDL_Surface* image;
    int hover_screen;
    /*< private >*/
    WindinkeditMinimapPrivate* _priv;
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
