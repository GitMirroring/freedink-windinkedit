#include "windinkedit-main.h"

#include "Globals.h"
#include "Colors.h"
#include "windinkedit-dmod.h"
#include "windinkedit-graphics-manager.h"
#include "windinkedit-map.h"
#include "windinkedit-minimap.h"
#include "Engine.h" /* Game_Main() */
#include "Modes.h"
#include "Undo.h"
#include "HardTileSelector.h"

#include "SDL.h"

G_BEGIN_DECLS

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

/**
 * Static bootstrap method
 */
void windinkedit_main_init()
{
  printf("windinkedit_main_init\n");
  /* Grab video buffer initialized with SDL_WINDOWID by the GUI */
  lpddsback = SDL_GetVideoSurface();
  // lpddsback = SDL_SetVideoMode(new_width, new_height, 0, SDL_SWSURFACE | SDL_RESIZABLE);
  // lpddsback = SDL_SetVideoMode(640, 480, 0, SDL_SWSURFACE | SDL_RESIZABLE);

  graphics_manager = WINDINKEDIT_GRAPHICS_MANAGER(g_object_new(WINDINKEDIT_TYPE_GRAPHICS_MANAGER, NULL));

  colorformat = lpddsback->format->BytesPerPixel;
// gchar* main_dink_path = g_strdup("/downloads/dink");
  gchar* dink_path      = g_strdup("/downloads/dink/dink");

  Game_Init();	// load config, init colors and auto-save

  gchar *my_dmod_path = g_strdup("/downloads/dink/dink");
  WindinkeditDmod* dmod = windinkedit_dmod_new();
  int retval = windinkedit_dmod_open(dmod, dink_path, my_dmod_path);
  g_return_if_fail(retval == 1/*true*/);
  current_dmod = dmod;

  current_map = windinkedit_dmod_get_map(dmod);
  windinkedit_map_set_graphics_size(current_map, 640, 480);

  undo_buffer = new Undo();
  hard_tile_selector = new HardTileSelector();
//  tile_selector = new TileSelector();
//  sprite_selector = windinkedit_sprite_selector_new();

// 	sprite_library.readList();
// 	sprite_selector.createList();
//	mainWnd->GetLeftPane()->PopulateTree();
  Game_Main();

//  free(main_dink_path);
  free(dink_path);
  free(my_dmod_path);
}

void windinkedit_main_quit()
{
  hard_tile_selector->unloadAllBitmaps();
  delete hard_tile_selector;
//  g_object_unref(sprite_selector);
  delete undo_buffer;
  Game_Shutdown();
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

WindinkeditMap* windinkedit_main_get_map(WindinkeditMain *self)
{
  return current_map;
}

WindinkeditMinimap* windinkedit_main_get_minimap(WindinkeditMain *self)
{
  return current_map->minimap;
}

void windinkedit_main_test_fill(WindinkeditMain *self)
{
  SDL_Rect dst = {100, 100, 200, 200};
  SDL_FillRect(lpddsback, &dst, SDL_MapRGB(lpddsback->format, 0, 0, 255));
}

void windinkedit_main_map_drawScreens(WindinkeditMain *self)
{
  windinkedit_map_drawScreens(current_map);
}

void windinkedit_main_map_centerOnScreen(WindinkeditMain *self, int screen_maths)
{
  int col = screen_maths % MAP_COLUMNS;
  int row = screen_maths / MAP_COLUMNS;

  int x_location = col * (SCREEN_WIDTH + screen_gap) + SCREEN_WIDTH / 2 - (current_map->window_width / 2);
  int y_location = row * (SCREEN_HEIGHT + screen_gap) + SCREEN_HEIGHT / 2 - (current_map->window_height / 2);
  windinkedit_map_updateMapPosition(current_map, x_location, y_location);
}

G_END_DECLS
