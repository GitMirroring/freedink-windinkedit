SUBDIRS = . python2.x/site-packages/windinkedit

# Look for either 'dink' or 'dink.exe':
AM_CPPFLAGS = -DEXEEXT=\"$(EXEEXT)\"

## Common objs
noinst_LTLIBRARIES = libwindinkedit.la
libwindinkedit_la_SOURCES = Colors.cpp Colors.h Common.cpp Common.h	\
	Engine.cpp Engine.h gfx_fonts.c gfx_fonts.h Globals.cpp		\
	Globals.h GraphicsManager.cpp GraphicsManager.h			\
	HardTileSelector.cpp HardTileSelector.h ImportMap.cpp		\
	ImportMap.h Interface.cpp Interface.h LeftView.cpp LeftView.h	\
	MainFrame_Base.cpp MainFrame_Base.h MainFrame.cpp MainFrame.h	\
	Map.cpp Map.h Map2.cpp Minimap.cpp Minimap.h OpenDmod.cpp	\
	OpenDmod.h OpenDmod_Base.cpp OpenDmod_Base.h rect.c rect.h	\
	resource.h SDL_port.cpp SDL_port.h Screen.cpp Screen.h		\
	Sequence.cpp Sequence.h Sprite.cpp Sprite.h SpriteSelector.cpp	\
	SpriteSelector.h Structs.h Tile.cpp Tile.h TileSelector.cpp	\
	TileSelector.h Tools.cpp Tools.h Undo.cpp Undo.h vgasys_fon.c	\
	vgasys_fon.h WinDinkeditDoc.cpp WinDinkeditDoc.h		\
	WinDinkeditView.cpp WinDinkeditView.h windinkedit-main.cpp	\
	windinkedit-main.h
libwindinkedit_la_CFLAGS = $(GLIB_CFLAGS) $(GOBJECT_CFLAGS)
libwindinkedit_la_CXXFLAGS = $(libwindinkedit_la_CFLAGS)
libwindinkedit_la_LIBS = $(GLIB_LIBS) $(GOBJECT_LIBS)


CLEANFILES = $(BUILT_SOURCES)
