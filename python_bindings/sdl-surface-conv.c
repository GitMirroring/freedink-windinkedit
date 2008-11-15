#include <glib-object.h>

/**
 * Register pointer type (you'll use the WINDINKEDIT_TYPE_SDL_SURFACE
 * macro to call it)
 */
GType
windinkedit_sdl_psurface_get_type (void)
{
  static GType our_type = 0;
  
  if (our_type == 0)
    our_type = g_pointer_type_register_static ("pSDL_Surface");

  return our_type;
}
