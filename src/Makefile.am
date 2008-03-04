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


## Old C++&wxWidgets executable
#bin_PROGRAMS = windinkeditwx
#windinkeditwx_SOURCES = 
## Additional .h, matching .cpp's aren't ported yet
#windinkeditwx_SOURCES += SpriteEditor.h SpriteLibrary.h
## MFC dialogs
#windinkeditwx_SOURCES += DmodPropertiesDialog.h Fastfile.h		\
#	ImportScreen.h Options.h ScreenProperties.h ScriptCompressor.h	\
#	SpriteLibraryEntry.h SpriteProperties.h VisionChange.h
##wxWidget startup:
#windinkeditwx_SOURCES += WinDinkedit.cpp WinDinkedit.h
#windinkeditwx_LDADD = libwindinkedit.la

# Those will be automatically generated before the rest of the source
# code. In addition, they will be included in tarballs, so people
# won't need wxglade to compile a release :) Using $(srcdir) so that
# the .po build system will find them (when available)
BUILT_SOURCES = $(srcdir)/MainFrame_Base.cpp			\
	$(srcdir)/MainFrame_Base.h $(srcdir)/OpenDmod_Base.cpp	\
	$(srcdir)/OpenDmod_Base.h

# wxGlade (GUI builder) 2-steps code generation
.wxg.xrc:
	$(WXGLADE) -g XRC -o $@ $<
.xrc.cpp:
	$(WXRC) -c -e -o $@ -n Init$* $<
#	Fix GCC-4.2 + wxrc-2.6 warning
	sed -i -e 's/$*:://g' $*.h


## Python module
# (in doubt, compare with the PyGtk build system)
pkgpyexec_LTLIBRARIES = _pywindinkedit.la
# We use a _module.so naming convention, because module 'windinkedit'
# is the "pure Python" module, and we complete it with '_windinkedit'
# (see __init__.py).
_pywindinkedit_la_SOURCES = _pywindinkedit.c _pywindinkeditmodule.c	\
	_pywindinkedit.override _pywindinkedit.defs
_pywindinkedit_la_LIBADD = libwindinkedit.la
_pywindinkedit_la_CPPFLAGS = $(PYGOBJECT_CFLAGS) -I $(PYTHON_INCLUDES)
_pywindinkedit_la_LIBS = $(PYGOBJECT_LIBS)
# Not a classic shared library - see
# http://sources.redhat.com/ml/automake/2003-07/msg00048.html
_pywindinkedit_la_LDFLAGS = -module -avoid-version	\
	-export-symbols-regex init_pywindinkedit

# Make a symlink in the current directory, so we can test the Python sources
all-local:
	$(LN_S) -f ../.libs/_pywindinkedit.so windinkedit/
clean-local:
	$(RM) -f windinkedit/_pywindinkedit.so

# The .defs can be bootstrapped automatically, but h2def is very
# basic, so it's better to continue the maintenance manually. We leave
# the following as comment for reference.
#pywindinkedit.defs: windinkedit-main.h
#	python /usr/share/pygtk/2.0/codegen/h2def.py $^ > $@

# Misc: PyGTK uses this:
#if PLATFORM_WIN32
#common_ldflags += -no-undefined
#endif


## Python sources
bin_SCRIPTS = windinkeditpy
pkgpython_PYTHON = windinkedit/main.py windinkedit/pygtksdl.py windinkedit/__init__.py

# Generated bindings
BUILT_SOURCES += _pywindinkedit.c
_pywindinkedit.c: _pywindinkedit.defs _pywindinkedit.override
	pygtk-codegen-2.0 --prefix _pywindinkedit \
	--override _pywindinkedit.override \
	_pywindinkedit.defs > $@


CLEANFILES = $(BUILT_SOURCES)
