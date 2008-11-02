AUTOMAKE_OPTIONS = gnits
# Tell 'aclocal' to search for macros in autotools/m4/, and install
# shared (/usr/share/aclocal) macros that we use there
ACLOCAL_AMFLAGS = -I autotools/m4 --install

SUBDIRS = lib python_bindings python share/windinkedit bin

# Copy those directly and recursively:
EXTRA_DIST = bootstrap doc

dist-hook:
	find $(distdir) -name '*~' | xargs -r rm -f

.PHONY: run debug
run: all
	PYTHONPATH=python_bindings:python bin/windinkedit

debug: all
	PYTHONPATH=python_bindings:python G_DEBUG=fatal_warnings gdb --args python bin/windinkedit
