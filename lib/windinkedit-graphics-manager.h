#ifndef WINDINKEDIT_GRAPHICS_MANAGER_H
#define WINDINKEDIT_GRAPHICS_MANAGER_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <glib-object.h>
#include "SDL.h"
#include "rect.h"

#define WINDINKEDIT_TYPE_GRAPHICS_MANAGER         (windinkedit_graphics_manager_get_type ())
#define WINDINKEDIT_GRAPHICS_MANAGER(obj)         (G_TYPE_CHECK_INSTANCE_CAST ((obj), WINDINKEDIT_TYPE_GRAPHICS_MANAGER, WindinkeditGraphicsManager))
#define WINDINKEDIT_GRAPHICS_MANAGER_CLASS(klass) (G_TYPE_CHECK_CLASS_CAST ((klass), WINDINKEDIT_TYPE_GRAPHICS_MANAGER, WindinkeditGraphicsManagerClass))
#define WINDINKEDIT_IS_GRAPHICS_MANAGER(obj)	    (G_TYPE_CHECK_INSTANCE_TYPE ((obj), WINDINKEDIT_TYPE_GRAPHICS_MANAGER))
#define WINDINKEDIT_IS_GRAPHICS_MANAGER_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), WINDINKEDIT_TYPE_GRAPHICS_MANAGER))
#define WINDINKEDIT_GRAPHICS_MANAGER_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), WINDINKEDIT_TYPE_GRAPHICS_MANAGER, WindinkeditGraphicsManagerClass))

  typedef struct _WindinkeditGraphicsManager WindinkeditGraphicsManager;
  typedef struct _WindinkeditGraphicsManagerClass WindinkeditGraphicsManagerClass;
  typedef struct _WindinkeditGraphicsManagerPrivate WindinkeditGraphicsManagerPrivate;

  typedef struct GRAPHICQUE GRAPHICQUE;
  struct GRAPHICQUE
  {
    struct GRAPHICQUE* next;
    struct GRAPHICQUE* prev;
    SDL_Surface** surface;
  };
  
  struct _WindinkeditGraphicsManager {
    GObject parent;
    /*< private >*/
    WindinkeditGraphicsManagerPrivate* _priv;
  };

  struct _WindinkeditGraphicsManagerClass {
    GObjectClass parent;
  };

  /* used by WINDINKEDIT_TYPE_GRAPHICS_MANAGER */
  GType windinkedit_graphics_manager_get_type(void);

  /* API. */
  GRAPHICQUE* windinkedit_graphics_manager_addGraphic(WindinkeditGraphicsManager* self, SDL_Surface** surface);
  int windinkedit_graphics_manager_moveLocation(WindinkeditGraphicsManager* self, GRAPHICQUE* location);
  int windinkedit_graphics_manager_removeAllVideoMemGraphics(WindinkeditGraphicsManager* self);
  int windinkedit_graphics_manager_removeGraphics(WindinkeditGraphicsManager* self, int amount);
  SDL_Surface *windinkedit_graphics_manager_allocateSurface(WindinkeditGraphicsManager* self, int width, int height);
  int windinkedit_graphics_manager_checkMemory(WindinkeditGraphicsManager* self);
  void windinkedit_graphics_manager_empty(WindinkeditGraphicsManager* self);
  
#ifdef __cplusplus
}
#endif

#endif
