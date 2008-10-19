#!/usr/bin/env python

# Widgets that handle input depending on the mode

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


from gtksdl import GtkSDL
import windinkedit

class Multiplexer(GtkSDL):
    def __init__(self):
        GtkSDL.__init__(self, 640, 480)
        self.game_initialized = False
        self.engine = windinkedit.Main()
        self.mode = MinimapMode
        self.connect_after('map-event', Multiplexer.on_map_event)
        self.connect('motion-notify-event', Multiplexer.on_motion_notify_event)
        self.connect('button-press-event', Multiplexer.on_button_press_event)

    # Start SDL when we're ready to draw
    def on_map_event(self, *args):
        # Init engine
        if self.game_initialized == False:
            windinkedit.init()
            self.game_initialized = True
            self.engine.rebuild_screen()
        self.connect('size-allocate', Multiplexer.on_size_allocate)

    # Generic event handlers
    def on_motion_notify_event(self, motion_event):
        self.mode.on_motion_notify_event(self, motion_event)
    def on_size_allocate(self, allocation):
        self.mode.on_size_allocate(self, allocation)
    def on_button_press_event(self, event):
        self.mode.button_press_event(self, event)


class Mode:
    @staticmethod
    def on_motion_notify_event(widget, motion_event):
        pass
    @staticmethod
    def on_button_press_event(widget, event):
        pass
    @staticmethod
    def on_size_allocate(widget, allocation):
        pass

class MinimapMode(Mode):
    @staticmethod
    def on_motion_notify_event(widget, motion_event):
        print "on_motion_notify_event", motion_event.x, motion_event.y, motion_event.is_hint
        x = motion_event.x
        y = motion_event.y
        if (motion_event.is_hint):
            state = motion_event.window.get_pointer()
            x = state[0]
            y = state[1]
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
        #gtk.gdk.event_request_motions(motion_event)

    @staticmethod
    def on_button_press_event(widget, event):
        widget.engine.mouse_left_pressed(int(event.x), int(event.y))

    @staticmethod
    def on_size_allocate(widget, allocation):
        widget.engine.resize(allocation.width, allocation.height)
        widget.engine.rebuild_screen()
