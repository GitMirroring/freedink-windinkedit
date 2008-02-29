#!/usr/bin/env python

# WinDinkedit startup

# Copyright (C) 2008  Sylvain Beucler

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

# Based on pygtk-2.12.1/examples/gtk/widget.py

import sys, os

import gobject
import gtk
from gtk import gdk

import pygame
import time

if gtk.pygtk_version < (2, 8):
    print "PyGtk 2.8 or later required for this example"
    raise SystemExit


# A quite simple gtk.Widget subclass which demonstrates how to add
# include the SDL display in your application.

class PyGtkWidget(gtk.Widget):
    def __init__(self, width, height, resize_hook=None):
        # width, height: initial size of the SDL window
        # regen_hook: a function to call when the regenerate the SDL
        # screen surface after a resize event
        gtk.Widget.__init__(self)
        self.set_size_request(width, height)
        self.resize_hook = resize_hook
        self.invalidate = False

    # GtkWidget

    def do_realize(self):
        # The do_realize method is responsible for creating GDK (windowing system)
        # resources. In this example we will create a new gdk.Window which we
        # then draw on

        # First set an internal flag telling that we're realized
        self.set_flags(self.flags() | gtk.REALIZED)
        #self.unset_flags(gtk.DOUBLE_BUFFERED)
        self.set_double_buffered(False)

        # Create a new gdk.Window which we can draw on.
        # Also say that we want to receive exposure events by setting
        # the event_mask
        self.window = gdk.Window(
            self.get_parent_window(),
            width=self.allocation.width,
            height=self.allocation.height,
            window_type=gdk.WINDOW_CHILD,
            wclass=gdk.INPUT_OUTPUT, # a window for graphics and events
            event_mask=self.get_events() | gdk.EXPOSURE_MASK)

        # Associate the gdk.Window with ourselves, Gtk+ needs a reference
        # between the widget and the gdk window
        self.window.set_user_data(self)

        # Attach the style to the gdk.Window, a style contains colors and
        # GC contextes used for drawing
        self.style.attach(self.window)

        # The default color of the background should be what
        # the style (theme engine) tells us.
        self.style.set_background(self.window, gtk.STATE_NORMAL)
        self.window.move_resize(*self.allocation)

    def do_unrealize(self):
        # The do_unrealized method is responsible for freeing the GDK resources

        # De-associate the window we created in do_realize with ourselves
        self.window.set_user_data(None)

    def do_map_event(self, *args):
        # 'realize' is too early, it causes a X error if SDL tries
        # to access the Window. 'map-event' is fine.
        handle = self.window.xid
        size = self.size_request()
        os.environ['SDL_WINDOWID'] = str(handle)
        pygame.init()
        screen = pygame.display.set_mode(size, pygame.VIDEORESIZE)

    def do_size_allocate(self, allocation):
        # The do_size_allocate is called by when the actual size is known
        # and the widget is told how much space could actually be allocated

        # Save the allocated space
        self.allocation = allocation
        # If we're realized, move and resize the window to the
        # requested coordinates/positions
        if self.flags() & gtk.REALIZED:
            self.window.move_resize(*allocation)

            size = (allocation.width, allocation.height)
            screen = pygame.display.get_surface()
            pygame.display.set_mode(size, pygame.VIDEORESIZE)
            if self.resize_hook != None:
                self.resize_hook()
            self.invalidate = True

    def do_expose_event(self, event):
        if self.invalidate == True:
            self.invalidate = False
            # Flush to get the gdk.Window resize into account right
            # now (so SDL won't be clipped in the previous Window
            # rectangle):
            display = self.get_display()
            display.flush()
            # Ask to redraw the whole screen after we're done with the
            # current graphics updates, including subwindow
            # moves. Otherwise, SDL may be drawn under other windows
            # (such as buttons) and not refreshed later on (because
            # Gtk doesn't expect the screen to be flushed before all
            # expose events are processed)
            self.window.invalidate_rect(None, False)
            return
        
        # Don't allow Gtk+ to believe we didn't touch the
        # graphics (expose-event signal is not sent in some
        # situation if we don't use the gc, and then parts of
        # the window are left un-refreshed)
        gc = self.window.new_gc()

        # Redraw the exposed portion of the window
        pygame.display.update(pygame.Rect(event.area.x, event.area.y,
                                          event.area.width, event.area.height))

gobject.type_register(PyGtkWidget)


def main(args):
    win = gtk.Window()
    win.set_border_width(5)
    win.set_title('Widget test')
    win.connect('delete-event', gtk.main_quit)

    pane = gtk.HPaned()
    win.add(pane)

    def regen_screen():
        screen = pygame.display.get_surface()
        screen.fill((0, 0, 255))
    w = PyGtkWidget(640, 480, regen_screen)
    pane.add(w)

    button = gtk.Button('Quit')
    button.connect('clicked', gtk.main_quit)
    pane.add(button)

    def init():
        # <initialize your engine>
        regen_screen()
        pygame.display.flip()
        return False # only once
    	# or:
        #time.sleep(0.1)
        #return True # do it again
    gobject.idle_add(init)

    win.show_all()
    gtk.main()

if __name__ == '__main__':
    sys.exit(main(sys.argv))
