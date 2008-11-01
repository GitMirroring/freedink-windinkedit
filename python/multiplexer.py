#!/usr/bin/env python

# Widgets that handle input depending on the mode

# Copyright (C) 2001, 2002  Gary Hertel
# Copyright (C) 2002, 2003  Michael S. Braecklein Jr.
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


from gettext import gettext as _

import gtk.gdk
import pygame

from gtksdl import GtkPygame
import windinkedit

class Multiplexer(GtkPygame):
    def __init__(self, status_bar):
        GtkPygame.__init__(self, 640, 480)
        self.game_initialized = False
        self.status = status_bar
        self.engine = windinkedit.Main()
        self.mode = MinimapMode
        self.busy = False
        # SDL init
        self.connect_after('map-event', Multiplexer.on_map_event)
        # Proxy events
        self.connect('motion-notify-event', Multiplexer.on_motion_notify_event)
        self.connect('button-press-event',  Multiplexer.on_button_press_event)
        self.connect('key-press-event',     Multiplexer.on_key_press_event)
        # Enable mouse events
        self.set_events(self.get_events()
                        #| gtk.gdk.KEY_PRESS_MASK  # default
                        | gtk.gdk.POINTER_MOTION_MASK
                        | gtk.gdk.BUTTON_PRESS_MASK | gtk.gdk.BUTTON_RELEASE_MASK
                        | gtk.gdk.POINTER_MOTION_HINT_MASK)
        # Tell Gtk that we can grab the keyboard focus (and events)
        self.set_flags(self.flags() | gtk.CAN_FOCUS)

    # Start SDL when we're ready to draw
    def on_map_event(self, *args):
        # Init engine
        if self.game_initialized == False:
            windinkedit.init()
            self.game_initialized = True
            self.minimap = self.engine.get_minimap()
            def callback_progress(minimap, cur_screen):
                self.status.set_progress_percentage(1.0 * cur_screen / 768)
                # Force GUI update
                while gtk.events_pending():
                    gtk.main_iteration()
            self.minimap.connect('progress', callback_progress)
            self.engine.rebuild_screen()
        self.connect('size-allocate', Multiplexer.on_size_allocate)
        # Get keyboard focus (instead of confusingly setting it to the
        # menu bar by default)
        self.grab_focus()

    # Proxy event handlers
    def on_motion_notify_event(self, motion_event):
        self.grab_focus() # grab keyboard focus on mouseover
        self.mode.on_motion_notify_event(self, motion_event)
        self.redraw()
    def on_button_press_event(self, event):
        self.grab_focus() # grab keyboard focus on click
        self.mode.on_button_press_event(self, event)
        self.redraw()
    def on_key_press_event(self, event):
        self.mode.on_key_press_event(self, event)
        self.redraw()
    def on_size_allocate(self, allocation):
        self.mode.on_size_allocate(self, allocation)
        self.redraw()

    def redraw(self):
        self.mode.redraw(self)
        # Generic refresh
        #pygame.display.flip()

	#graphics_manager.checkMemory();


class Mode:
    @staticmethod
    def on_motion_notify_event(widget, motion_event):
        pass
    @staticmethod
    def on_button_press_event(widget, event):
        pass
    @staticmethod
    def on_key_press_event(widget, allocation):
        pass
    @staticmethod
    def on_size_allocate(widget, allocation):
        pass
    @staticmethod
    def redraw(widget):
        pass

class MinimapMode(Mode):
    @staticmethod
    def on_motion_notify_event(widget, motion_event):
        print "on_motion_notify_event", motion_event.x, motion_event.y, motion_event.is_hint
        x = motion_event.x
        y = motion_event.y
        if (motion_event.is_hint):
            #state = motion_event.window.get_pointer()
            #x = state[0]
            #y = state[1]
            pass
        widget.engine.mouse_move(int(x), int(y))
        # The last motion we get may be different than the final
        # mouse position, in which case the display processing
        # does not match the mouse position at the end of the
        # series of mouse motions, which confuses the
        # user. event_request_motions should fix this, by
        # requesting more mouse events once we're done with the
        # processing, but apparently it does not work if the mouse
        # stopped moving when that function is called. So instead
        # we use the gtk.window.get_pointer() trick above, which
        # is not recommended by the documentation.

        #widget.status.set_status("screen: %.3d, x: %.3d, y: %.3d" % (hover_screen, 0, 0))
        cur_screen = widget.minimap.getScreenAt(int(x), int(y))
        widget.status.set_status("screen: %.3d, x: %.3d, y: %.3d" % (cur_screen, 0, 0))
        widget.minimap.highlight(cur_screen)

        gtk.gdk.event_request_motions(motion_event)

    @staticmethod
    def on_button_press_event(widget, event):
        widget.engine.mouse_left_pressed(int(event.x), int(event.y))
        # int x_location = selfp->hover_x_screen * (SCREEN_WIDTH + screen_gap) + SCREEN_WIDTH / 2 - (selfp->map->window_width / 2);
        # int y_location = selfp->hover_y_screen * (SCREEN_HEIGHT + screen_gap) + SCREEN_HEIGHT / 2 - (selfp->map->window_height / 2);

        # windinkedit_map_updateMapPosition(selfp->map, x_location, y_location);
        screen_maths = widget.minimap.getScreenAt(int(event.x), int(event.y)) - 1
        widget.engine.map_centerOnScreen(screen_maths)
        widget.mode = ScreenMode
        return False

    @staticmethod
    def on_key_press_event(widget, event):
        # Space - compute minimap
        if (event.keyval == gtk.gdk.keyval_from_name('space')):
            widget.busy = True
            widget.status.set_status(_("Minimap detailing in progress (ESC to stop)"))
            # compute minimap
            complete = widget.minimap.drawMap()
            widget.status.set_progress_percentage(0)
            if (complete < 0):
                widget.status.set_status(_("Aborted minimap detailing"))
            else:
                widget.status.set_status(_("Finished minimap detailing"))
            widget.busy = False
        elif (event.keyval == gtk.gdk.keyval_from_name('Escape')):
            widget.minimap.stopRendering()
        print gtk.gdk.keyval_name(event.keyval)

    @staticmethod
    def on_size_allocate(widget, allocation):
        widget.engine.resize(allocation.width, allocation.height)
        widget.engine.rebuild_screen()

    @staticmethod
    def redraw(widget):
        # Specific
        # draw a box around the selected tile
        widget.minimap.render()

        #ScreenText("Press F12 to Toggle this text, and F5 to change it's color.", 70);
        #ScreenText("Press Spacebar to detail minimap. Click a square to view it.", 50);
        #ScreenText("Right click on any map square to select it's details.", 30);


class ScreenMode(Mode):
    @staticmethod
    def on_motion_notify_event(widget, motion_event):
        pass

    @staticmethod
    def on_button_press_event(widget, event):
        pass

    @staticmethod
    def on_key_press_event(widget, event):
        # Tab - back to minimap
        if (event.keyval == gtk.gdk.keyval_from_name('Tab')):
            widget.mode = MinimapMode

    @staticmethod
    def on_size_allocate(widget, allocation):
        pass

    @staticmethod
    def redraw(widget):
        widget.engine.map_drawScreens()
        pygame.display.flip()
        pass
