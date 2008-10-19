#include "windinkedit-main.h"

#include "Globals.h"
#include "Colors.h"
#include "windinkedit-map.h"
#include "Engine.h" /* Game_Main() */

#include "SDL.h"

extern "C"
{
  /**
   * Static bootstrap method
   */
  void windinkedit_main_init ()
  {
    printf("windinkedit_main_init\n");
    /* Grab video buffer initialized with SDL_WINDOWID by the GUI */
    lpddsback = SDL_GetVideoSurface();
    mapRect.left = mapRect.top = 0;
    mapRect.right = lpddsback->w;
    mapRect.bottom = lpddsback->h;

    colorformat = lpddsback->format->BytesPerPixel;
    main_dink_path = g_strdup("/downloads/dink");      /* global var */
    dink_path      = g_strdup("/downloads/dink/dink"); /* global var */

    gchar *my_dmod_path = g_strdup("/downloads/dink/dink");
    current_map = WINDINKEDIT_MAP(g_object_new (WINDINKEDIT_TYPE_MAP, "dmod-path", my_dmod_path, NULL));
  }

  void windinkedit_main_rebuild_screen (WindinkeditMain *self)
  {
    printf("windinkedit_main_rebuild_screen\n");
    Game_Main();
  }

  void windinkedit_main_mouse_move (WindinkeditMain *self, int x, int y)
  {
//    mouseMove(x, y);
  }

  void windinkedit_main_mouse_left_pressed (WindinkeditMain *self, int x, int y)
  {
//    mouseLeftPressed(x, y);
  }

  void windinkedit_main_resize (WindinkeditMain *self, int w, int h)
  {
//    gui_OnSize(w, h);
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
