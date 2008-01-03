CXX := g++
CXXFLAGS := -Wall -O0 -g -c `sdl-config --cflags` `wx-config --cxxflags` 
LDLIBS := `sdl-config --libs` `wx-config --libs`

all: WinDinkedit
OBJS=WinDinkedit.o Globals.o OpenDmod_Base.o OpenDmod.o			\
	MainFrame_Base.o MainFrm.o Colors.o GraphicsManager.o Map.o	\
	Map2.o SDL_port.o Screen.o Sprite.o Engine.o


# WinDinkedit: Colors.o Common.o DmodPropertiesDialog.o Engine.o		\
# 	Fastfile.o \ GetFolderDlg.o Globals.o GraphicsManager.o		\
# 	HardTileSelector.o ImportMap.o ImportScreen.o Interface.o	\
# 	LeftView.o MainFrm.o Map2.o Map.o Minimap.o NewDmodDialog.o	\
# 	OpenDmod.o Options.o Screen.o ScreenProperties.o		\
# 	ScriptCompressor.o Sequence.o Sprite.o SpriteEditor.o		\
# 	SpriteLibrary.o SpriteLibraryEntry.o SpriteProperties.o		\
# 	SpriteSelector.o StatusBar.o Tile.o TileSelector.o Tools.o	\
# 	Undo.o VisionChange.o WinDinkedit.o WinDinkeditDoc.o		\
# 	WinDinkeditView.o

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
	rm -f $(OBJS) WinDinkedit OpenDmod_Base.h MainFrame_Base.h
