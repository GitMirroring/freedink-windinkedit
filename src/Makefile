CXX := g++
CXXFLAGS := -Wall -O0 -g -c `sdl-config --cflags` `wx-config --cxxflags` 
LDLIBS := `sdl-config --libs` -lSDL_image -lSDL_ttf -lSDL_gfx `wx-config --libs`

all: WinDinkedit
OBJS=WinDinkedit.o Globals.o OpenDmod_Base.o OpenDmod.o			\
	MainFrame_Base.o MainFrm.o Colors.o GraphicsManager.o Map.o	\
	Map2.o SDL_port.o Screen.o Sprite.o Engine.o Undo.o Tools.o	\
	Sequence.o Common.o Minimap.o Tile.o ImportMap.o		\
	WinDinkeditDoc.o LeftView.o Interface.o WinDinkeditView.o	\
	SpriteSelector.o


# WinDinkedit: Colors.o Common.o Engine.o Fastfile.o Globals.o		\
# 	GraphicsManager.o HardTileSelector.o ImportMap.o		\
# 	ImportScreen.o Interface.o Map2.o Map.o Minimap.o Options.o	\
# 	Screen.o ScreenProperties.o Sequence.o Sprite.o SpriteEditor.o	\
# 	SpriteLibrary.o SpriteLibraryEntry.o SpriteProperties.o		\
# 	SpriteSelector.o Tile.o TileSelector.o Tools.o Undo.o		\
# 	WinDinkedit.o VisionChange.o ScriptCompressor.o			\
# 	WinDinkeditDoc.o WinDinkeditView.o NewDmodDialog.o OpenDmod.o	\
# 	DmodPropertiesDialog.o StatusBar.o GetFolderDlg.o LeftView.o	\
# 	MainFrm.o

WinDinkedit: $(OBJS)
# Compile resources first
WinDinkedit.cpp: OpenDmod_Base.cpp MainFrame_Base.cpp

%.cpp: %.xrc
	wxrc -c -e -o $@ -n Init$* $<
#	Fix GCC-4.2 + wxrc-2.6 warning
	sed -i -e 's/$*:://g' $*.h
%.xrc: %.wxg
	wxglade -g XRC -o $@ $<

clean:
	rm -f $(OBJS) WinDinkedit OpenDmod_Base.cpp OpenDmod_Base.h	\
		OpenDmod_Base.o MainFrame_Base.cpp MainFrame_Base.h	\
		MainFrame_Base.o
