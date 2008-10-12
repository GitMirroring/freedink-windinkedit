AUTOMAKE_OPTIONS = gnits
# Tell 'aclocal' to search for macros in autotools/m4/, and install
# shared (/usr/share/aclocal) macros that we use there
ACLOCAL_AMFLAGS = -I autotools/m4 --install

SUBDIRS = bin lib share/windinkedit

# Copy those directly and recursively:
EXTRA_DIST = bootstrap doc

dist-hook:
	find $(distdir) -name '*~' | xargs -r rm -f
