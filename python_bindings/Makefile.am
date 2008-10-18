## Python module
# (in doubt, compare with the PyGtk build system)
pkgpyexec_LTLIBRARIES = _pywindinkedit.la
# We use a _module.so naming convention, because module 'windinkedit'
# is the "pure Python" module, and we complete it with '_windinkedit'
# (see __init__.py).
_pywindinkedit_la_SOURCES = _pywindinkedit.c _pywindinkeditmodule.c	\
	_pywindinkedit.override _pywindinkedit.defs
_pywindinkedit_la_LIBADD = ../lib/libwindinkedit.la
_pywindinkedit_la_CPPFLAGS = $(PYGOBJECT_CFLAGS) -I$(PYTHON_INCLUDES) -I../lib
_pywindinkedit_la_LIBS = $(PYGOBJECT_LIBS)
# Not a classic shared library - see
# http://sources.redhat.com/ml/automake/2003-07/msg00048.html
_pywindinkedit_la_LDFLAGS = -module -avoid-version	\
	-export-symbols-regex init_pywindinkedit

# The .defs can be bootstrapped automatically, but h2def is very
# basic, so it's better to continue the maintenance manually. We leave
# the following as comment for reference.
#pywindinkedit.defs: windinkedit-main.h
#	python /usr/share/pygtk/2.0/codegen/h2def.py $^ > $@

# Misc: PyGTK uses this:
#if PLATFORM_WIN32
#common_ldflags += -no-undefined
#endif


# Generated bindings
BUILT_SOURCES = _pywindinkedit.c
_pywindinkedit.c: _pywindinkedit.defs _pywindinkedit.override
	pygtk-codegen-2.0 --prefix _pywindinkedit \
	--override _pywindinkedit.override \
	_pywindinkedit.defs > $@

../lib/libwindinkedit.la:
	cd .. && $(MAKE) $(AM_MAKEFLAGS) $@
