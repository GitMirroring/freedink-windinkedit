#include "windinkedit-minimap.h"

#include "SDL.h"
#include "SDL_image.h"
#include "SDL_port.h"
#include "rect.h"

#include "Colors.h"
#include "Common.h"
#include "Engine.h"
#include "Globals.h"
#include "windinkedit-map.h"
#include "MainFrame.h"
#include "Screen.h"


/*************/
/**  Class  **/
/**         **/
/*************/

static GObjectClass *parent_class = NULL;

enum {
        WINDINKEDIT_MINIMAP_CONSTRUCT_MAP = 1,
};


/** Private fields **/

#define selfp (self->_priv)

struct _WindinkeditMinimapPrivate {
  Uint32 grid_color;
  int hover_x_screen, hover_y_screen;
  double x_scale, y_scale;
  WindinkeditMap* map;
  SDL_Surface* mapSquareImage[4];
  SDL_Surface* buf;
};



static void
___instance_init(GTypeInstance   *instance,
		 gpointer         g_class)
{
  WindinkeditMinimap* self = (WindinkeditMinimap*)instance;
  SDL_Surface *tmp = SDL_CreateRGBSurface(SDL_SWSURFACE,
					  SCREEN_WIDTH, SCREEN_HEIGHT, 24,
					  0, 0, 0, 0);
  self->_priv = G_TYPE_INSTANCE_GET_PRIVATE(self, WINDINKEDIT_TYPE_MINIMAP, WindinkeditMinimapPrivate);
  //image = SDL_DisplayFormat(tmp);
  self->image = NULL;
  free(tmp);
  selfp->mapSquareImage[0] = NULL;
  selfp->mapSquareImage[1] = NULL;
  selfp->mapSquareImage[2] = NULL;
  selfp->mapSquareImage[3] = NULL;
  
  selfp->grid_color = color_black;
  
  selfp->hover_x_screen = 0;
  selfp->hover_y_screen = 0;
}

/**
 * Run after properties are set
 */
static void
___constructed(GObject* object)
{
  WindinkeditMinimap* self = WINDINKEDIT_MINIMAP(object);
  windinkedit_minimap_loadSurface(self);
}



static void
___get_property(GObject      *object,
		guint         property_id,
		GValue       *value,
		GParamSpec   *pspec)
{
  WindinkeditMinimap *self = (WindinkeditMinimap *) object;
  
  switch (property_id) {
  case WINDINKEDIT_MINIMAP_CONSTRUCT_MAP:
    g_value_set_object(value, selfp->map);
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(object,property_id,pspec);
    break;
  }
}

static void
___set_property (GObject      *object,
		 guint         property_id,
		 const GValue *value,
		 GParamSpec   *pspec)
{
  WindinkeditMinimap *self = (WindinkeditMinimap *) object;
  
  switch (property_id) {
  case WINDINKEDIT_MINIMAP_CONSTRUCT_MAP:
    if (selfp->map != NULL)
      g_object_unref(selfp->map);
    selfp->map = WINDINKEDIT_MAP(g_value_get_object(value));
    /* map is passed by reference */
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(object,property_id,pspec);
    break;
  }
}

/**
 * Drop all references to objects that may reference us
 */
static void
___dispose (GObject *obj)
{
  WindinkeditMinimap *self = (WindinkeditMinimap *)obj;

  g_object_unref(selfp->map);

  /* Chain up to the parent class */
  G_OBJECT_CLASS (parent_class)->dispose (obj);
}

/**
 * Clean-up object (after dispose)
 */
static void
___finalize(GObject *obj)
{
  WindinkeditMinimap *self = (WindinkeditMinimap *)obj;

  if (self->image != NULL)
    SDL_FreeSurface(self->image);
  
  for (int i = 0; i < 4; i++)
    {
      if (selfp->mapSquareImage[i] != NULL)
	SDL_FreeSurface(selfp->mapSquareImage[i]);
    }
}


static void
___class_init (gpointer g_class,
	       gpointer g_class_data)
{
  GObjectClass *gobject_class = G_OBJECT_CLASS (g_class);
  WindinkeditMinimapClass *klass = WINDINKEDIT_MINIMAP_CLASS (g_class);
  GParamSpec *pspec;

  gobject_class->constructed = ___constructed;
  gobject_class->set_property = ___set_property;
  gobject_class->get_property = ___get_property;
  gobject_class->dispose = ___dispose;
  gobject_class->finalize = ___finalize;

  g_type_class_add_private(g_class, sizeof(WindinkeditMinimapPrivate));
  parent_class = G_OBJECT_CLASS(g_type_class_peek_parent(klass));
  
  pspec = g_param_spec_object("map",
			      "Minimap map nick",
			      "Map to render in the minimap",
			      WINDINKEDIT_TYPE_MAP /* type */,
			      (GParamFlags)(G_PARAM_CONSTRUCT_ONLY | G_PARAM_READWRITE));
  g_object_class_install_property (gobject_class,
				   WINDINKEDIT_MINIMAP_CONSTRUCT_MAP,
				   pspec);

  /* Minimap progress signal */
  WindinkeditMinimapClass *this_class = WINDINKEDIT_MINIMAP_CLASS(g_class);
  this_class->progress_signal_id =
    g_signal_new("progress",
		 G_TYPE_FROM_CLASS(g_class),
		 (GSignalFlags)(G_SIGNAL_RUN_LAST | G_SIGNAL_NO_RECURSE | G_SIGNAL_NO_HOOKS),
		 NULL /* class closure */,
		 NULL /* accumulator */,
		 NULL /* accu_data */,
		 g_cclosure_marshal_VOID__INT /* c_marshaller */,
		 G_TYPE_NONE /* return_type */,
		 1 /* n_params */,
		 G_TYPE_INT);
  this_class->finished_signal_id =
    g_signal_new("finished",
		 G_TYPE_FROM_CLASS(g_class),
		 (GSignalFlags)(G_SIGNAL_RUN_LAST | G_SIGNAL_NO_RECURSE | G_SIGNAL_NO_HOOKS),
		 NULL /* class closure */,
		 NULL /* accumulator */,
		 NULL /* accu_data */,
		 g_cclosure_marshal_VOID__VOID /* c_marshaller */,
		 G_TYPE_NONE /* return_type */,
		 0 /* n_params */);
}

GType windinkedit_minimap_get_type (void)
{
  static GType type = 0;
  if (type == 0) {
    static const GTypeInfo info = {
      sizeof (WindinkeditMinimapClass),
      NULL,   /* base_init */
      NULL,   /* base_finalize */
      (GClassInitFunc) ___class_init,   /* class_init */
      NULL,   /* class_finalize */
      NULL,   /* class_data */
      sizeof (WindinkeditMinimap),
      0,      /* n_preallocs */
      ___instance_init   /* instance_init */
    };
    type = g_type_register_static (G_TYPE_OBJECT,
				   "WindinkeditMinimapType",
				   &info, (GTypeFlags)0);
  }
  return type;
}


/***********/
/**  API  **/
/**       **/
/***********/


#define MINI_MAP_WIDTH		SQUARE_WIDTH * MAP_COLUMNS
#define MINI_MAP_HEIGHT		SQUARE_HEIGHT * MAP_ROWS

#define SQUARE_EMPTY_NAME	"S06.bmp"
#define SQUARE_EMPTY		0
#define SQUARE_USED_NAME	"S07.bmp"
#define SQUARE_USED		1
#define SQUARE_MIDI_NAME	"S12.bmp"
#define SQUARE_MIDI		2
#define SQUARE_INDOOR_NAME	"S13.bmp"
#define SQUARE_INDOOR		3


int windinkedit_minimap_unloadSurface(WindinkeditMinimap *self)
{
  if (self->image != NULL)
    SDL_FreeSurface(self->image);
  return true;
}

int windinkedit_minimap_reloadSurface(WindinkeditMinimap *self)
{
  windinkedit_minimap_loadSurface(self);
  windinkedit_minimap_render(self);
  return 1;
}

// loads the 
int windinkedit_minimap_loadSquare(WindinkeditMinimap *self, const char *filename, int square_num)
{
  if (selfp->mapSquareImage[square_num] != NULL)
    return false;
  
  // load the map squares
  char bmp_file[PATH_MAX];
  
  SDL_Surface *tmp_surface = NULL;
  int error = 0;
  
  sprintf(bmp_file, "%sTiles/%s", selfp->map->dmod_path, filename);
  if ((tmp_surface = IMG_Load(bmp_file)) == NULL)
    {
      fprintf(stderr, "Cannot load tile %s\n", bmp_file);
      // try loading from the dink dmod directory
      sprintf(bmp_file, "%sTiles/%s", dink_path, filename);
      if ((tmp_surface = IMG_Load(bmp_file)) == NULL)
	{
	  fprintf(stderr, "Cannot load tile %s\n", bmp_file);
	  error = 1;
	}
    }
  selfp->mapSquareImage[square_num] = SDL_DisplayFormat(tmp_surface);
  SDL_FreeSurface(tmp_surface);
  
  if (error == 1)
    return false;
  return true;
}

int windinkedit_minimap_loadSurface(WindinkeditMinimap *self)
{
  self->image = graphics_manager.allocateSurface(MINI_MAP_WIDTH, MINI_MAP_HEIGHT);
  /* Temporary buffer to render the minimap on */
  selfp->buf = graphics_manager.allocateSurface(MINI_MAP_WIDTH, MINI_MAP_HEIGHT);
  
  windinkedit_minimap_loadSquare(self, SQUARE_EMPTY_NAME, SQUARE_EMPTY);
  windinkedit_minimap_loadSquare(self, SQUARE_USED_NAME, SQUARE_USED);
  windinkedit_minimap_loadSquare(self, SQUARE_MIDI_NAME, SQUARE_MIDI);
  windinkedit_minimap_loadSquare(self, SQUARE_INDOOR_NAME, SQUARE_INDOOR);
  
  // set color key to black
  Uint32 color_key = color_black;
  
  // now set the color key for source blitting
  SDL_SetColorKey(selfp->mapSquareImage[SQUARE_MIDI], SDL_SRCCOLORKEY, color_key);
  SDL_SetColorKey(selfp->mapSquareImage[SQUARE_INDOOR], SDL_SRCCOLORKEY, color_key);
  
  windinkedit_minimap_drawSquares(self);
  
  return 1;
}

// draws the entire minimap
int windinkedit_minimap_drawMap(WindinkeditMinimap *self)
{
	struct rect src_rect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
	struct rect dst_rect;

	dst_rect.top = 0;
	dst_rect.bottom = SQUARE_HEIGHT;

	int cur_screen = 0;
	// UNUSED: char buffer[50];

	// make clip box for use when rendering each screen
	struct rect clip_box = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};

	for (int y = 0; y < MAP_ROWS; y++)
	{
	  // Stop if ESC is pressed
// 		SDL_PumpEvents();
// 		Uint8 *keystate = SDL_GetKeyState(NULL);
// 		if (keystate[KEY_ESC])
// 			return true;

		dst_rect.left = 0;
		dst_rect.right = SQUARE_WIDTH;
		for (int x = 0; x < MAP_COLUMNS; x++, cur_screen++)
		{
			// UNUSED: int temp = double(double(double(cur_screen) / (MAP_ROWS * MAP_COLUMNS)) * 100);

			//skip if it doesn't need to be updated and if the option is enabled
			if (!selfp->map->miniupdated[cur_screen] || !fast_minimap_update)
			{
				// fills the back buffer with black
				if (selfp->map->screen[cur_screen] != NULL)
				{
					fill_rect(selfp->buf, &src_rect, selfp->grid_color);
					selfp->map->screen[cur_screen]->drawTiles(0, 0, selfp->buf);
					selfp->map->screen[cur_screen]->drawSprites(0, 0, clip_box, selfp->buf);
					BltStretch(self->image, &dst_rect, selfp->buf, &src_rect);
				}
				else
				{
					fill_rect(self->image, &dst_rect, selfp->grid_color);
				}
				// show progress is active
				if (show_minimap_progress)
				  {
				    Blt(lpddsback, &dst_rect, self->image, &dst_rect);
				    SDL_UpdateRect(lpddsback,
						   dst_rect.left, dst_rect.top,
						   dst_rect.right-dst_rect.left, dst_rect.bottom-dst_rect.top);
				  }
				selfp->map->miniupdated[cur_screen] = true;
			}
			dst_rect.left += SQUARE_WIDTH;
			dst_rect.right += SQUARE_WIDTH;

			g_signal_emit(self, WINDINKEDIT_MINIMAP_GET_CLASS(self)->progress_signal_id,
				      0 /* details */, cur_screen);
		}
		dst_rect.top += SQUARE_HEIGHT;
		dst_rect.bottom += SQUARE_HEIGHT;
	}
	g_signal_emit(self, WINDINKEDIT_MINIMAP_GET_CLASS(self)->finished_signal_id, 0);
	return 1;
}

// draws purple or red tile on minimap for target screen
int windinkedit_minimap_renderMapSquare(WindinkeditMinimap *self, int cur_screen)
{
	int x_square = cur_screen % MAP_COLUMNS;
	int y_square = cur_screen / MAP_COLUMNS;

	struct rect dest = {0, 0, SQUARE_WIDTH, 0};
	dest.left = x_square * SQUARE_WIDTH;
	dest.top = y_square * SQUARE_HEIGHT;
	dest.right = dest.left + SQUARE_WIDTH;
	dest.bottom = dest.top + SQUARE_HEIGHT;

	// draw blank screen tile
	if (selfp->map->screen[cur_screen] == NULL)
	{
		Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_EMPTY], NULL);
	}	
	else
	{
		// draw non-blank screen tile
		Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_USED], NULL);
		if (selfp->map->midi_num[cur_screen] != 0)
			Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_MIDI], NULL);
		if (selfp->map->indoor[cur_screen] == 1)
			Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_INDOOR], NULL);
	}

	return true;
}

// draws purple and red tiles for entire minimap
int windinkedit_minimap_drawSquares(WindinkeditMinimap *self)
{
	struct rect dest = {0, 0, SQUARE_WIDTH, SQUARE_HEIGHT};
	int cur_screen = 0;

	for (int y = 0; y < MAP_ROWS; y++)
	{
		dest.right = SQUARE_WIDTH;
		dest.left = 0;
		for (int x = 0; x < MAP_COLUMNS; x++)
		{
			// draw blank screen tile
			if (selfp->map->screen[cur_screen] == NULL)
			{
				Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_EMPTY], NULL);
			}
			// draw non-blank screen tile
			else
			{
				Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_USED], NULL);
				if (selfp->map->midi_num[cur_screen] != 0)
					Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_MIDI], NULL);
				if (selfp->map->indoor[cur_screen] == 1)
					Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_INDOOR], NULL);
			}

			cur_screen++;

			dest.left += SQUARE_WIDTH;
			dest.right += SQUARE_WIDTH;
		}
		dest.bottom += SQUARE_HEIGHT;
		dest.top += SQUARE_HEIGHT;
	}

	return true;
}

// used when importing a screen from another map
int windinkedit_minimap_renderImportMap(WindinkeditMinimap *self, int screen_order[], int midi_num[], int indoor[])
{
	int cur_screen = 0;

	struct rect dest = {0, 0, SQUARE_WIDTH, SQUARE_HEIGHT};
	for (int y = 0; y < MAP_ROWS; y++)
	{
		dest.right = SQUARE_WIDTH;
		dest.left = 0;
		for (int x = 0; x < MAP_COLUMNS; x++)
		{
			if (screen_order[cur_screen] == 0)
			{
				Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_EMPTY], NULL);
			}
			else
			{
				Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_USED], NULL);
				if (midi_num[cur_screen] != 0)
					Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_MIDI], NULL);
				if (indoor[cur_screen] == 1)
					Blt(self->image, &dest, selfp->mapSquareImage[SQUARE_INDOOR], NULL);

			}

			dest.left += SQUARE_WIDTH;
			dest.right += SQUARE_WIDTH;

			cur_screen++;
		}
		dest.bottom += SQUARE_HEIGHT;
		dest.top += SQUARE_HEIGHT;
	}

	return true;
}

// draws the minimap onto the screen
void windinkedit_minimap_render(WindinkeditMinimap *self)
{
  BltStretch(lpddsback, NULL, self->image, NULL);
  windinkedit_minimap_drawGrid(self);
}

// draws a box around the currently highlighted screen
int windinkedit_minimap_drawGrid(WindinkeditMinimap *self)
{
	struct rect dest = {int(selfp->x_scale * double(selfp->hover_x_screen)), int(selfp->y_scale * double(selfp->hover_y_screen)), 
		int(selfp->x_scale * double(selfp->hover_x_screen + 1)), int(selfp->y_scale * double(selfp->hover_y_screen + 1))};
	drawBox(dest, color_minimap_screen_selected, 1);

	return true;
}

void windinkedit_minimap_updateHoverPosition(WindinkeditMinimap *self, int x, int y)
{
	// displays screen coordinates of mouse pointer
	selfp->hover_x_screen = int(double(x) / selfp->x_scale);
	selfp->hover_y_screen = int(double(y) / selfp->y_scale);
	self->hover_screen = selfp->hover_y_screen * MAP_COLUMNS + selfp->hover_x_screen;
	mainWnd->updateMousePos(self->hover_screen + 1, 0, 0);
}

// calculates the x and y location of the screen
void windinkedit_minimap_loadScreen(WindinkeditMinimap *self)
{
	int x_location = selfp->hover_x_screen * (SCREEN_WIDTH + screen_gap) + SCREEN_WIDTH / 2 - (selfp->map->window_width / 2);
	int y_location = selfp->hover_y_screen * (SCREEN_HEIGHT + screen_gap) + SCREEN_HEIGHT / 2 - (selfp->map->window_height / 2);

	windinkedit_map_updateMapPosition(selfp->map, x_location, y_location);

	selfp->map->render_state = SHOW_SCREEN;
	Game_Main();
}

void windinkedit_minimap_resizeScreen(WindinkeditMinimap *self)
{
	selfp->x_scale = double(SQUARE_WIDTH) * double(selfp->map->window_width) / double(MINI_MAP_WIDTH);
	selfp->y_scale = double(SQUARE_HEIGHT) * double(selfp->map->window_height) / double(MINI_MAP_HEIGHT);
}

int windinkedit_minimap_getScreen(WindinkeditMinimap *self)
{
  return self->hover_screen;
}
