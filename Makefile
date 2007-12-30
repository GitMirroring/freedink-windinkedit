CXX := g++
CXXFLAGS := -Wall -O0 -g -c `sdl-config --cflags` `wx-config --cxxflags` 
LIBS := `sdl-config --libs` `wx-config --libs`

all: WinDinkedit

WinDinkedit: Colors.o Common.o DmodPropertiesDialog.o Engine.o		\
	Fastfile.o \ GetFolderDlg.o Globals.o GraphicsManager.o		\
	HardTileSelector.o ImportMap.o ImportScreen.o Interface.o	\
	LeftView.o MainFrm.o Map2.o Map.o Minimap.o NewDmodDialog.o	\
	OpenDmod.o Options.o Screen.o ScreenProperties.o		\
	ScriptCompressor.o Sequence.o Sprite.o SpriteEditor.o		\
	SpriteLibrary.o SpriteLibraryEntry.o SpriteProperties.o		\
	SpriteSelector.o StatusBar.o Tile.o TileSelector.o Tools.o	\
	Undo.o VisionChange.o WinDinkedit.o WinDinkeditDoc.o		\
	WinDinkeditView.o
