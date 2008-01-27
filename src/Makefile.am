# Look for either 'dink' or 'dink.exe':
AM_CPPFLAGS = -DEXEEXT=\"$(EXEEXT)\"

bin_PROGRAMS = windinkedit
windinkedit_SOURCES = WinDinkedit.cpp Globals.cpp OpenDmod_Base.cpp	\
	OpenDmod.cpp MainFrame_Base.cpp MainFrm.cpp Colors.cpp		\
	GraphicsManager.cpp Map.cpp Map2.cpp SDL_port.cpp Screen.cpp	\
	Sprite.cpp Engine.cpp Undo.cpp Tools.cpp Sequence.cpp		\
	Common.cpp Minimap.cpp Tile.cpp ImportMap.cpp			\
	WinDinkeditDoc.cpp LeftView.cpp Interface.cpp			\
	WinDinkeditView.cpp SpriteSelector.cpp rect.c WinDinkedit.h	\
	Globals.h OpenDmod_Base.h OpenDmod.h MainFrame_Base.h		\
	MainFrm.h Colors.h GraphicsManager.h Map.h SDL_port.h Screen.h	\
	Sprite.h Engine.h Undo.h Tools.h Sequence.h Common.h Minimap.h	\
	Tile.h ImportMap.h WinDinkeditDoc.h LeftView.h Interface.h	\
	WinDinkeditView.h SpriteSelector.h resource.h rect.h Structs.h	\
	DmodPropertiesDialog.h Fastfile.h HardTileSelector.h		\
	ImportScreen.h Options.h ScreenProperties.h ScriptCompressor.h	\
	SpriteEditor.h SpriteLibrary.h SpriteLibraryEntry.h		\
	SpriteProperties.h TileSelector.h VisionChange.h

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
