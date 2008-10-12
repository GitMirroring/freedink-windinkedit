#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

# Copyright (C) 2007, 2008  Sylvain Beucler

# This file is part of GNU FreeDink

# GNU FreeDink is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 3 of the License, or
# (at your option) any later version.

# GNU FreeDink is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# General Public License for more details.

# You should have received a copy of the GNU General Public License
# along with this program.  If not, see
# <http://www.gnu.org/licenses/>.

AC_PREREQ(2.61)
AC_INIT([WinDinkedit],[1.4.1],[bug-freedink@gnu.org])
AC_CONFIG_AUX_DIR(autotools)
# For future version of aclocal (meanwhile see
# Makefile.am:ACLOCAL_AMFLAGS)
AC_CONFIG_MACRO_DIR(autotools/m4)
AC_CONFIG_HEADER([config.h])
AM_INIT_AUTOMAKE([gnits dist-bzip2 dist-zip])
# Try disabling static objects to avoid double compilation
LT_INIT([disable-static])
LT_PREREQ([2.2])

# Checks for programs.
AC_PROG_CXX

# Python dev
AM_PATH_PYTHON([2.3])
# $(PYTHON_INCLUDES), from autotools/m4/python.m4
AM_CHECK_PYTHON_HEADERS(,[AC_MSG_ERROR(could not find Python headers)])

dnl Check for SDL
SDL_VERSION=1.2.0
AC_ARG_VAR([SDL_CONFIG], [Path to the sdl-config utility, it needs to
  be redefined (and saved by autoconf) for cross-compilation.])
AM_PATH_SDL($SDL_VERSION,
  :,
  AC_MSG_WARN([*** SDL version $SDL_VERSION not found!]); LACK_LIBSDL=1
)
CPPFLAGS="$CPPFLAGS $SDL_CFLAGS"
CXXFLAGS="$CXXFLAGS $SDL_CFLAGS"
LIBS="$LIBS $SDL_LIBS"

AC_CHECK_LIB(SDL_gfx,zoomSurface,,AC_MSG_WARN([You need to install SDL_gfx]); LACK_LIBSDL_GFX=1)
AC_CHECK_LIB(SDL_ttf,TTF_Init,,AC_MSG_WARN([You need to install SDL_ttf]); LACK_LIBSDL_TTF=1)
AC_CHECK_LIB(SDL_image,IMG_ReadXPMFromArray,,AC_MSG_WARN([You need to install SDL_image]); LACK_LIBSDL_IMAGE=1)
# Check that SDL_ttf is 2.0.9 minimum (TTF_BOLD_STYLE fix)
AC_MSG_CHECKING([SDL_ttf version >= 2.0.9])
AC_RUN_IFELSE(
  [AC_LANG_PROGRAM(
    [
#include "SDL.h"
#include "SDL_ttf.h"
    ],
    [[
SDL_version *link_version;
link_version = TTF_Linked_Version();
if (link_version->major < 2)
{
   return 1;
}
else if (link_version->major == 2)
{
  /* if (link_version->minor >= 0) */
  if (link_version->patch < 9)
    return 1;
  return 0;
}
else
{
  /* major > 2 */
  return 0;
}
    ]])],
    [AC_MSG_RESULT([yes])],
    [AC_MSG_RESULT([no]); AC_MSG_WARN([Your version of SDL_ttf is too old (need >= 2.0.9)]); LACK_LIBSDL_TTF=1],
    [AC_MSG_RESULT([yes (cross-compiling; assumed OK...)])]
)


# http://www.wxwidgets.org/wiki/index.php/Autoconf
AM_OPTIONS_WXCONFIG
reqwx=2.4.0
AM_PATH_WXCONFIG($reqwx, wxWin=1)
if test "$wxWin" != 1; then
	AC_MSG_ERROR([
		wxWidgets must be installed on your system.
 
		Please check that wx-config is in path, the directory
		where wxWidgets libraries are installed (returned by
		'wx-config --libs' or 'wx-config --static --libs' command)
		is in LD_LIBRARY_PATH or equivalent variable and
		wxWidgets version is $reqwx or above.
		])
fi
 
CPPFLAGS="$CPPFLAGS $WX_CPPFLAGS"
CXXFLAGS="$CXXFLAGS $WX_CXXFLAGS_ONLY"
CFLAGS="$CFLAGS $WX_CFLAGS_ONLY"
LIBS="$LIBS $WX_LIBS"

AC_CHECK_PROG(WXGLADE, wxglade, wxglade)
if test x"$WXGLADE" = x""; then
  AC_MSG_WARN([You need to install wxglade])
  LACK_WXGLADE=1
fi

AC_CHECK_PROG(WXRC, wxrc, wxrc)
if test x"$WXRC" = x""; then
  AC_MSG_WARN([You need to install wxrc (comes with wxWidgets)])
  LACK_WXRC=1
fi


AC_CHECK_PROG(PYGTK_CODEGEN, pygtk-codegen-2.0, pygtk-codegen-2.0)
if test x"$PYGTK_CODEGEN" = x""; then
  AC_MSG_WARN([You need to install pygtk-codegen-2.0 (comes with PyGTK development files)])
  LACK_PYGTK_CODEGEN=1
fi

PKG_CHECK_MODULES([GLIB], [glib-2.0],
  AC_DEFINE([HAVE_GLIB], [], [glib library (-lglib-2.0)]),
  AC_MSG_WARN($GLIB_PKG_ERRORS); LACK_GLIB=1)

PKG_CHECK_MODULES([GOBJECT], [gobject-2.0],
  AC_DEFINE([HAVE_GOBJECT], [], [gobject library (-lgobject-2.0)]),
  AC_MSG_WARN($GOBJECT_PKG_ERRORS); LACK_GOBJECT=1)

PKG_CHECK_MODULES([PYGOBJECT], [pygobject-2.0],
  AC_DEFINE([HAVE_PYGOBJECT], [], [pygobject library ()]),
  AC_MSG_WARN($PYGOBJECT_PKG_ERRORS); LACK_PYGOBJECT=1)


# Efficient I/O block size (not available under woe) (BZip.cpp)
AC_CHECK_MEMBERS([struct stat.st_blksize])

# Somewhat optional. Defines matching contants in config.h
# (e.g. HAVE_SDL_FRAMERATE_H). Using a temporary CPPFLAGS to include
# Gnulib's src and build directories ($top_srcdir and $top_builddir
# not present here for some reason). Also sdl-config lacks a
# --cppflags switch so we use SDL_CFLAGS.
# http://lists.gnu.org/archive/html/bug-gnulib/2007-10/msg00157.html
# http://lists.gnu.org/archive/html/bug-gnulib/2007-12/msg00149.html
old_CPPFLAGS="$CPPFLAGS"
CPPFLAGS="$CPPFLAGS $SDL_CFLAGS -I${srcdir}/gnulib/lib -I./gnulib/lib"
AC_CHECK_HEADERS(SDL.h SDL_rotozoom.h SDL_framerate.h SDL_image.h,
  [], AC_MSG_WARN([Could not find necessary SDL libs headers]); LACK_HEADERS=1)
CPPFLAGS="$old_CPPFLAGS"


echo
echo "Errors recap:"
error=0
warning=0

# SDL
if test "$LACK_LIBSDL" = 1; then
   echo "* You need to install the libSDL";
   error=1
fi
if test "$LACK_LIBSDL_GFX" = 1; then
   echo "* You need to install the SDL_gfx library";
   error=1
fi
if test "$LACK_LIBSDL_TTF" = 1; then
   echo "* You need to install the SDL_ttf library, version >= 2.0.9";
   error=1
fi
if test "$LACK_LIBSDL_IMAGE" = 1; then
   echo "* You need to install the SDL_image library";
   error=1
fi

# glib/gobject
if test "$LACK_GLIB" = 1; then
   echo "* You need to install the glib library";
   error=1
fi
if test "$LACK_GOBJECT" = 1; then
   echo "* You need to install the gobject library";
   error=1
fi
if test "$LACK_PYGOBJECT" = 1; then
   echo "* You need to install the pygobject library";
   error=1
fi
if test "$LACK_PYGTK_CODEGEN" = 1; then
   echo "* You need to install pygtk-codegen-2.0 (comes with PyGTK development files)";
   error=1
fi

# Necessary until the Gtk transition is complete
if test "$LACK_WXGLADE" = 1; then
   echo "* You need to install wxGlade (for GUI code generation)";
   error=1
fi
if test "$LACK_WXRC" = 1; then
   echo "* You need to install wxrc (wxWidgets .xrc resource compiler)";
   error=1
fi

if test "$error" = 0 -a "$LACK_HEADERS" = 1; then
   echo "* You lack some library headers (.h) - see warnings above."
   #error=1
   warning=1
fi

if test "$error" = 1; then
  echo
  echo "There are errors - stopping. Please check the reports above."
  echo "If dependencies (such as SDL_gfx) are missing,"
  echo "please check BUILD for distro package names."
  exit 1
elif test "$warning" = 1; then
  echo
  echo "There are warnings - let's continue for now,"
  echo "but please check make sure nothing is missing."
else
  echo "* No errors"
fi
echo

AC_CONFIG_FILES([Makefile bin/Makefile bin/windinkedit lib/Makefile
  lib/python2.x/site-packages/windinkedit/Makefile \
  share/windinkedit/Makefile ])

AC_OUTPUT

echo "Now you can type 'make' to compile $PACKAGE_STRING"
