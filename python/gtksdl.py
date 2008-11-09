#!/usr/bin/env python

# Gtk widget to embed the SDL main surface using pygame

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
    print "PyGtk 2.8 or later required for the GtkPygame widget"
    raise SystemExit


# A quite simple gtk.Widget subclass which demonstrates how to include
# the SDL display in your application.

class GtkPygame(gtk.Widget):
    def __init__(self, width, height):
        # width, height: initial size of the SDL window
        # regen_hook: a function to call when the regenerate the SDL
        # screen surface after a resize event
        gtk.Widget.__init__(self)
        
        # Set the widget size - unfortunately this becomes the minimal
        # size as well. Gtk+ apparently doesn't have a "preferred" or
        # "natural" size concept, only a "minimum size". I don't know
        # if there's a work-around for this.
        self.set_size_request(width, height)
        
        self.sdl_initialized = False
        self.invalidate = False

        # TODO: accept SDL flags so as to support OpenGL

    # GtkWidget

    def do_realize(self):
        # The do_realize method is responsible for creating GDK (windowing system)
        # resources. In this example we will create a new gdk.Window which we
        # then draw on

        # First set an internal flag telling that we're realized
        self.set_flags(self.flags() | gtk.REALIZED)

        # Prevent Gtk from overwritting us with the widget backbuffer
        self.set_double_buffered(False)

        # Doesn't help
        #self.set_app_paintable(True)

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

        # The following line prevents drawing an unnecessary
        # background; however when the program is slow on startup, or
        # crashes/freezes, this results in some kind of transparent
        # window, and this is very confusing, so let's avoid it. This
        # background is only drawn when the widget is mapped.
        # self.window.set_back_pixmap(None, False)

        # Place the window where the widget was created
        self.window.move_resize(*self.allocation) # *v => expand 'v' as parameters
        self.send_configure()

    def do_unrealize(self):
        # The do_unrealized method is responsible for freeing the GDK resources

        # De-associate the window we created in do_realize with ourselves
        self.window.set_user_data(None)

    def do_map_event(self, *args):
        # A 'map-event' signal is generated when the widget is first
        # displayed.  'do_realize' is too early to init SDL, it causes a
        # X error if SDL tries to access the Window.

        # map may be called several times, for example if the widget is hidden by a maximized pane
        if self.sdl_initialized == False:
            # Perform the SDL_WINDOWID hack
            os.environ['SDL_WINDOWID'] = str(self.window.xid)
            pygame.init()
            self.sdl_initialized = True
        
        size = (self.allocation.width, self.allocation.height)
        pygame.display.set_mode(size, pygame.VIDEORESIZE)

    def do_size_allocate(self, allocation):
        # The do_size_allocate is called by when the actual size is known
        # and the widget is told how much space could actually be allocated

        # Save the allocated space
        self.allocation = allocation
        # If we're realized, move and resize the window to the
        # requested coordinates/positions
        if self.flags() & gtk.REALIZED:
            self.window.move_resize(*allocation) # *v => expand 'v' as parameters

            size = (allocation.width, allocation.height)
            pygame.display.set_mode(size, pygame.VIDEORESIZE)

            # Don't display.flush() here (see do_expose_event), let's
            # wait until all other gdk.Window from other widgets are
            # also move_resize'd (otherwise we might draw under them)
            self.invalidate = True
            self.send_configure()

    def do_expose_event(self, event):
        if self.invalidate == True:
            self.invalidate = False
            # Flush to get the gdk.Window resize into account right
            # now (so SDL won't be clipped in the previous gdk.Window
            # rectangle):
            display = self.get_display()
            display.flush()
        
        # Not so sure about this anymore, since we _are_ in an expose-event:
        # Don't let Gtk+ believe we didn't touch the graphics
        # (expose-event signal is optimized out in some situation if
        # we don't use the GC, and then parts of the window are left
        # un-refreshed)
        #gc = self.window.new_gc()

        # Redraw the exposed portion of the window
        pygame.display.update(pygame.Rect(event.area.x, event.area.y,
                                          event.area.width, event.area.height))
        # TODO: do all updates at once if event.count > 0?

    # Attempt to fix the resize bug by reproducing the C gtksdl
    # behavior - but apparently it doesn't help, so it's disabled
    def send_configure(self):
        return
        configure_event = gdk.Event(gdk.CONFIGURE)
        configure_event.window = self.window
        configure_event.send_event = True # sent explicitely
        configure_event.x = self.allocation.x
        configure_event.y = self.allocation.y
        configure_event.width = self.allocation.width
        configure_event.height = self.allocation.height
        #self.event(configure_event)
        gtk.main_do_event(configure_event)

    # TODO: there's still a bug sometimes when widening the window
    # (resize), where the SDL screen is reconstructed and
    # refreshed with the right size, but only a smaller part is
    # actually displayed.

    # TODO: properly quit SDL on destroy?

gobject.type_register(GtkPygame)


if __name__ == '__main__':
    import random

    def main(args):
        # Sample SDL app that changes the background color every 5
        # seconds.

        # It's a bare window because display bugs show up more easily
        # than when within a Box (which tries harder to refresh its
        # children than a top-level window) and hence the widget can
        # be better tested. Another good test is to instantiate a
        # GnomeApp and add it the widget using .set_contents(): the
        # status bar contains a gdk.Window that may stay on top of
        # SDL's if you display.flush() at the wrong time.

        # The SDL surface is also reconstructed every 5 seconds only -
        # it's not redrawn each time the 'init' is called. In between,
        # screen is refreshed using the SDL backbuffer, instead of
        # redrawing everything. This supports applications that redraw
        # screen as needed instead of doing so in a loop.

        # The screen is also reconstructed when the widget is
        # resized. This is mandatory to take the new size into
        # account, and because SDL clears the backbuffer anyway.

        win = gtk.Window()
        win.set_border_width(5)
        win.set_title('GtkPygame test')
        win.set_app_paintable(True)
        win.connect('delete-event', gtk.main_quit)

        def regen_screen():
            global color
            screen = pygame.display.get_surface()
            screen.fill(color)
            # Check that colors aren't swapped or anything
            pygame.draw.rect(screen, (255, 0, 0), (10, 10, 20, 20)) # R
            pygame.draw.rect(screen, (0, 255, 0), (30, 10, 20, 20)) # G
            pygame.draw.rect(screen, (0, 0, 255), (50, 10, 20, 20)) # B

        w = GtkPygame(640, 480)

        def on_map_event(self, *args):
            # Initialize game engine
            if self.game_initialized == True:
                return

            # Rebuild the screen content on resize
            def on_size_allocate(self, allocation):
                regen_screen()
            self.connect('size-allocate', on_size_allocate)

            # Start the game loop
            def game_loop():
                global color
                global last_update
                if (pygame.time.get_ticks() - last_update) > 5000:
                    last_update = pygame.time.get_ticks()
                    # change color every 5 seconds
                    r = random.randrange(255)
                    g = random.randrange(255)
                    b = random.randrange(255)
                    color = (r, g, b)
                    regen_screen()
                    pygame.display.flip()
        	#return False # only once
                time.sleep(.1)  # avoid 100% CPU utilization
                return True     # do it again asap
            # Attach game loop to Gtk
            gobject.idle_add(game_loop)
            game_initialized = True
        
        # Tell the engine to initialize after the SDL widget is mapped
        # on the screen (SDL screen initialized and visible). There
        # may be several map events during the widget lifetime, so we
        # need to tell if it's the first map event:
        w.game_initialized = False
        w.connect_after('map-event', on_map_event)
        
        win.add(w)
        win.show_all()
        gtk.main()

    last_update = -5000
    color = None
    sys.exit(main(sys.argv))
