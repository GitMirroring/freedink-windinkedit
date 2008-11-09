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

    def switch_mode(self, mode):
        self.mode = mode
        self.mode.redraw()
        

    # Start SDL when we're ready to draw
    def on_map_event(self, *args):
        # Init engine
        if self.game_initialized == False:
            windinkedit.init()
            self.dmod = windinkedit.Dmod()
            retval = self.dmod.open("/downloads/dink/dink", "/downloads/dink/dink")
            if retval != 1:
                print "Cannot open DMod"
                sys.exit
            self.game_initialized = True
            self.map = self.dmod.get_map()
            self.minimap = self.dmod.get_minimap()
            self.map.set_graphics_size(640, 480);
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

        self.screen_mode = ScreenMode(self.map, self)
        self.minimap_mode = MinimapMode(self.minimap, self)

        self.switch_mode(self.minimap_mode)

    # Proxy event handlers
    def on_motion_notify_event(self, motion_event):
        self.grab_focus() # grab keyboard focus on mouseover
        self.mode.on_motion_notify_event(motion_event)
        self.redraw()
    def on_button_press_event(self, event):
        self.grab_focus() # grab keyboard focus on click
        self.mode.on_button_press_event(event)
        self.redraw()
    def on_key_press_event(self, event):
        self.mode.on_key_press_event(event)
        self.redraw()
    def on_size_allocate(self, allocation):
        # Replicate resize on all modes even if not currently active
        self.minimap_mode.on_size_allocate(allocation)
        self.screen_mode.on_size_allocate(allocation)
	#windinkedit_sprite_selector_resizeScreen(sprite_selector);
 	#current_map->hard_tile_selector.resizeScreen();
        self.redraw()

    def redraw(self):
        self.mode.redraw()
        # Generic refresh
        pygame.display.flip()

	#graphics_manager.checkMemory();


class Mode:
    def on_motion_notify_event(self, motion_event):
        pass
    
    def on_button_press_event(self, event):
        pass
    
    def on_key_press_event(self, allocation):
        pass
    
    def on_size_allocate(self, allocation):
        pass
    
    def redraw(self):
        pass

class MinimapMode(Mode):
    def __init__(self, minimap, widget):
        self.minimap = minimap
        self.widget = widget

    def on_motion_notify_event(self, motion_event):
        print "on_motion_notify_event", motion_event.x, motion_event.y, motion_event.is_hint
        x = motion_event.x
        y = motion_event.y
        if (motion_event.is_hint):
            #state = motion_event.window.get_pointer()
            #x = state[0]
            #y = state[1]
            pass
        self.widget.engine.mouse_move(int(x), int(y))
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
        cur_screen = self.minimap.getScreenAt(int(x), int(y))
        self.widget.status.set_status("screen: %.3d, x: %.3d, y: %.3d" % (cur_screen, 0, 0))
        self.minimap.highlight(cur_screen)

        gtk.gdk.event_request_motions(motion_event)

    def on_button_press_event(self, event):
        self.widget.engine.mouse_left_pressed(int(event.x), int(event.y))
        # int x_location = selfp->hover_x_screen * (SCREEN_WIDTH + screen_gap) + SCREEN_WIDTH / 2 - (selfp->map->window_width / 2);
        # int y_location = selfp->hover_y_screen * (SCREEN_HEIGHT + screen_gap) + SCREEN_HEIGHT / 2 - (selfp->map->window_height / 2);

        screen_maths = self.minimap.getScreenAt(int(event.x), int(event.y)) - 1
        self.widget.engine.map_centerOnScreen(self.widget.map, screen_maths)
        self.widget.switch_mode(self.widget.screen_mode)
        return False

    def on_key_press_event(self, event):
        # Space - compute minimap
        if (event.keyval == gtk.gdk.keyval_from_name('space')):
            self.widget.busy = True
            self.widget.status.set_status(_("Minimap detailing in progress (ESC to stop)"))
            # compute minimap
            complete = self.minimap.drawMap()
            self.widget.status.set_progress_percentage(0)
            if (complete < 0):
                self.widget.status.set_status(_("Aborted minimap detailing"))
            else:
                self.widget.status.set_status(_("Finished minimap detailing"))
            self.widget.busy = False
        elif (event.keyval == gtk.gdk.keyval_from_name('Escape')):
            self.minimap.stopRendering()
        print gtk.gdk.keyval_name(event.keyval)

    def on_size_allocate(self, allocation):
	#windinkedit_minimap_resizeScreen(current_map->minimap);
        pass

    def redraw(self):
        # Specific
        # draw a box around the selected tile
        self.minimap.render()

        #ScreenText("Press F12 to Toggle this text, and F5 to change it's color.", 70);
        #ScreenText("Press Spacebar to detail minimap. Click a square to view it.", 50);
        #ScreenText("Right click on any map square to select it's details.", 30);


class ScreenMode(Mode):
    def __init__(self, map, widget):
        self.map = map
        self.widget = widget

    def on_motion_notify_event(self, motion_event):
        pass

    def on_button_press_event(self, event):
        pass

    def on_key_press_event(self, event):
        # Tab - back to minimap
        if (event.keyval == gtk.gdk.keyval_from_name('Tab')
            or event.keyval == gtk.gdk.keyval_from_name('Escape')):
            self.widget.switch_mode(self.widget.minimap_mode)
        elif (event.keyval == gtk.gdk.keyval_from_name('Left')):
            # windinkedit_map_updateMapPosition(selfp->map, x_location, y_location);
            #self.widget.map.updateMapPosition(.....)
            pass
        elif (event.keyval == gtk.gdk.keyval_from_name('Right')):
            pass

    def on_size_allocate(self, allocation):
        self.map.set_graphics_size(allocation.width, allocation.height)
        pass

    def redraw(self):
        self.widget.map.drawScreens()
        pygame.display.flip()
        pass
