#include "windinkedit-main.h"

#include "../Globals.h"
#include "../Colors.h"
#include "../Map.h" /* new Map() */
#include "../Engine.h" /* Game_Main() */

#include <wx/string.h>
#include "SDL.h"

extern "C"
{

  void windinkedit_main_init (WindinkeditMain *self)
  {
    printf("windinkedit_main_init\n");
    lpddsback = SDL_GetVideoSurface();
    mapRect.left = mapRect.top = 0;
    mapRect.right = lpddsback->w;
    mapRect.bottom = lpddsback->h;

    colorformat = lpddsback->format->BytesPerPixel;
    current_map = new Map(wxT("/downloads/dink/dink"));
    current_map->finishLoading();
  }

  void windinkedit_main_refresh (WindinkeditMain *self)
  {
    printf("windinkedit_main_refresh\n");
    Game_Main();
  }

  GType windinkedit_main_get_type (void)
  {
    static GType type = 0;
    if (type == 0) {
      static const GTypeInfo info = {
	sizeof (WindinkeditMainClass),
	NULL,   /* base_init */
	NULL,   /* base_finalize */
	NULL,   /* class_init */
	NULL,   /* class_finalize */
	NULL,   /* class_data */
	sizeof (WindinkeditMain),
	0,      /* n_preallocs */
	NULL    /* instance_init */
      };
      type = g_type_register_static (G_TYPE_OBJECT,
				     "WindinkeditMainType",
				     &info, (GTypeFlags)0);
    }
    return type;
  }
}
