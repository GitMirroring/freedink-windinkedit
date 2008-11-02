# Look for either 'dink' or 'dink.exe':
AM_CPPFLAGS = -DEXEEXT=\"$(EXEEXT)\"
AM_LDFLAGS  = -no-undefined 
## Common objs
noinst_LTLIBRARIES = libwindinkedit.la
libwindinkedit_la_SOURCES = windinkedit-sprite-selector.cpp		\
	windinkedit-sprite-selector.h windinkedit-graphics-manager.c	\
	windinkedit-graphics_manager.h windinkedit-main.cpp		\
	windinkedit-main.h windinkedit-map.cpp windinkedit-map.h	\
	windinkedit-minimap.cpp windinkedit-minimap.h			\
	windinkedit-screen.cpp windinkedit-screen.h			\
	windinkedit-sequence.cpp windinkedit-sequence.h			\
	windinkedit-sprite.cpp windinkedit-sprite.h			\
	windinkedit-sprite-editor.cpp windinkedit-sprite-editor.h	\
	windinkedit-tile.cpp windinkedit-tile.h Colors.c Colors.h	\
	Common.cpp Common.h Engine.cpp Engine.h gfx_fonts.c		\
	gfx_fonts.h Globals.cpp Globals.h HardTileSelector.cpp		\
	HardTileSelector.h ImportMap.cpp ImportMap.h MainFrame.cpp	\
	MainFrame.h Modes.cpp Modes.h rect.c rect.h resource.h		\
	SDL_port.cpp SDL_port.h Structs.h TileSelector.cpp		\
	TileSelector.h Tools.cpp Tools.h Undo.cpp Undo.h vgasys_fon.c	\
	vgasys_fon.h
libwindinkedit_la_CFLAGS = $(GLIB_CFLAGS) $(GOBJECT_CFLAGS)
libwindinkedit_la_CXXFLAGS = $(libwindinkedit_la_CFLAGS)
libwindinkedit_la_LIBS = $(GLIB_LIBS) $(GOBJECT_LIBS)


CLEANFILES = $(BUILT_SOURCES)
