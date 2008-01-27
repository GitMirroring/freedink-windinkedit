AUTOMAKE_OPTIONS = gnits

SUBDIRS = src

# Copy those directly and recursively:
EXTRA_DIST = bootstrap doc

dist-hook:
	find $(distdir) -name '*~' | xargs -r rm -f
