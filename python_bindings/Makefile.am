## Python module
# (in doubt, compare with the PyGtk build system)
pkgpyexec_LTLIBRARIES = _pywindinkedit.la
# We use a _module.so naming convention, because module 'windinkedit'
# is the "pure Python" module, and we complete it with '_windinkedit'
# (see __init__.py).
_pywindinkedit_la_SOURCES = _pywindinkedit.c _pywindinkeditmodule.c	\
	_pywindinkedit.override _pywindinkedit.defs.in			\
	sdl-surface-conv.c sdl-surface-conv.h
_pywindinkedit_la_LIBADD = ../lib/libwindinkedit.la
_pywindinkedit_la_CPPFLAGS = -I$(PYTHON_INCLUDES) $(PYGOBJECT_CFLAGS) $(PYGTK_CFLAGS)  $(GDK_CFLAGS) -I../lib
_pywindinkedit_la_LIBS = $(PYGOBJECT_LIBS) $(PYGTK_LIBS) $(GDK_LIBS)
# Not a classic shared library - see
# http://sources.redhat.com/ml/automake/2003-07/msg00048.html
_pywindinkedit_la_LDFLAGS = -module -avoid-version	\
	-export-symbols-regex init_pywindinkedit

# Mix manual (windinkedit-main.h) and generated Python bindings
MYGOBJECTS = ../lib/windinkedit-dmod.h ../lib/windinkedit-gc.h ../lib/windinkedit-map.h ../lib/windinkedit-minimap.h ../lib/windinkedit-screen.h ../lib/windinkedit-sequence.h ../lib/windinkedit-sprite.h ../lib/windinkedit-tile.h
_pywindinkedit.defs: Makefile.am _pywindinkedit.defs.in $(MYGOBJECTS)
	(cat _pywindinkedit.defs.in; python /usr/share/pygtk/2.0/codegen/h2def.py $(MYGOBJECTS)) > $@

# Misc: PyGTK uses this:
#if PLATFORM_WIN32
#common_ldflags += -no-undefined
#endif


# Generated bindings
PYGTK_DEFSDIR=`$(PKG_CONFIG) --variable=defsdir pygtk-2.0`
BUILT_SOURCES = _pywindinkedit.c _pywindinkedit.defs
_pywindinkedit.c: _pywindinkedit.defs _pywindinkedit.override
	pygtk-codegen-2.0 --prefix _pywindinkedit \
        --register $(PYGTK_DEFSDIR)/gdk-types.defs \
	--override _pywindinkedit.override \
	_pywindinkedit.defs > $@

../lib/libwindinkedit.la:
	cd .. && $(MAKE) $(AM_MAKEFLAGS) $@
