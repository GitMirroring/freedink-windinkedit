# Look for either 'dink' or 'dink.exe':
AM_CPPFLAGS = -DEXEEXT=\"$(EXEEXT)\"

bin_PROGRAMS = windinkedit
windinkedit_SOURCES = Colors.cpp Colors.h Common.cpp Common.h		\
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
	vgasys_fon.h WinDinkedit.cpp WinDinkedit.h WinDinkeditDoc.cpp	\
	WinDinkeditDoc.h WinDinkeditView.cpp WinDinkeditView.h
# Additional .h, matching .cpp's aren't ported yet
windinkedit_SOURCES += SpriteEditor.h SpriteLibrary.h
# MFC dialogs
windinkedit_SOURCES += DmodPropertiesDialog.h Fastfile.h		\
	ImportScreen.h Options.h ScreenProperties.h ScriptCompressor.h	\
	SpriteLibraryEntry.h SpriteProperties.h VisionChange.h

# Those will be automatically generated before the rest of the source
# code. In addition, they will be included in tarballs, so people
# won't need wxglade to compile a release :) Using $(srcdir) so that
# the .po build system will find them (when available)
BUILT_SOURCES = $(srcdir)/MainFrame_Base.cpp			\
	$(srcdir)/MainFrame_Base.h $(srcdir)/OpenDmod_Base.cpp	\
	$(srcdir)/OpenDmod_Base.h
CLEANFILES = $(BUILT_SOURCES)

# wxGlade (GUI builder) 2-steps code generation
.wxg.xrc:
	$(WXGLADE) -g XRC -o $@ $<
.xrc.cpp:
	$(WXRC) -c -e -o $@ -n Init$* $<
#	Fix GCC-4.2 + wxrc-2.6 warning
	sed -i -e 's/$*:://g' $*.h
