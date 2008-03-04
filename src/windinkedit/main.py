#!/usr/bin/env python

# WinDinkedit startup

# Copyright (C) 2003-2006 Rubens Ramos (GnoCHM)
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


import os, sys

import gtk
import gnome
import gnome.ui, gtk.glade

import pygame
import random
import time
import gobject
from pygtksdl import PyGtkSDL

from gettext import gettext as _

import windinkedit._pywindinkedit
from windinkedit._pywindinkedit import *

# When we autoconfiscate later, rename this file to .in and add it to
# configure.ac's AC_CONFIG_FILES
#version = '@VERSION@'
#appdatadir = '@APPDATADIR@'
ac_PACKAGE = 'windinkedit'
ac_PACKAGE_VERSION='1.4.1'

# Relocatable program tips
PKGDATADIR=None

class MainWin:
    class AboutBox:
        def __init__(self, win):
            self.win = win
            win.connect('delete_event', self.delete_event)

        # User clicked on "Close" button, or otherwise closed the
        # window
        def on_response(self, dialog, response, *args):
            self.win.hide()

        # Window is closed but we don't destroy it so we can show it
        # again later on
        def delete_event(self, *args):
            self.win.hide()
            return True # don't destroy the window

    # Main editor window
    def __init__(self):
        self.xml = gtk.glade.XML(os.path.join(PKGDATADIR, 'windinkedit.glade'),
                                 domain=ac_PACKAGE)

        self.win = self.xml.get_widget('wde_mainwin')
	#self.win = gtk.Window()
        if (self.win is None):
            print "Cannot load main window user interface."
            sys.exit(1)
        self.xml.signal_autoconnect(self)
        self.win.connect("destroy", gtk.main_quit)

	self.aboutbox = self.xml.get_widget('wde_aboutbox')
        tmp = self.AboutBox(self.aboutbox)
        self.xml.signal_autoconnect(tmp)

        custom = PyGtkSDL(640, 480)
        custom.game_initialized = False
        engine = Main()
        def on_map_event(self, *args):
            # Init engine
            if self.game_initialized == False:
                engine.init()
                self.game_initialized = True
                engine.rebuild_screen()
            custom.connect('size-allocate', on_size_allocate)

        def on_motion_notify_event(self, motion_event):
            print "on_motion_notify_event", motion_event.x, motion_event.y, motion_event.is_hint
            x = motion_event.x
            y = motion_event.y
            if (motion_event.is_hint):
                state = motion_event.window.get_pointer()
                x = state[0]
                y = state[1]
            engine.mouse_move(int(x), int(y))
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
        def on_size_allocate(self, allocation):
            engine.resize(allocation.width, allocation.height)
            engine.rebuild_screen()
        def on_button_press_event(self, event):
            engine.mouse_left_pressed(int(event.x), int(event.y))

        custom.connect_after('map-event', on_map_event)
        
        custom.connect('motion-notify-event', on_motion_notify_event)
        custom.connect('button-press-event', on_button_press_event)

        #self.win.set_contents(custom)
        hpaned1 = self.xml.get_widget('wde_pane')
        hpaned1.pack2(custom, resize=True, shrink=False)

        self.status = self.xml.get_widget('wde_appbar')

        self.treestore = gtk.TreeStore(str)
        visions = self.treestore.append(None, [_("Visions In Use")])
        self.treestore.append(visions, ["0"])
        self.treestore.append(None, [_("Scripts")])
        self.treestore.append(None, [_("Sprite Library")])

        self.treeview = self.xml.get_widget('wde_treeview')
        self.treeview.set_model(self.treestore)
        self.treeview.insert_column_with_attributes(0, 'Col0', gtk.CellRendererText(), text=0)
        self.treeview.set_headers_visible(False)
   
        custom.show()
        self.win.show()
        
    def on_about_activate(self, *args):
        # Help->About menu entry
        self.aboutbox.show()
        
def main(prefix):
    global PKGDATADIR
    PKGDATADIR=os.path.join(prefix, 'share', ac_PACKAGE)
    gnome_program = gnome.init('windinkedit', ac_PACKAGE_VERSION)
    inst = MainWin()
    inst.status.set_status(_("Welcome to WinDinkedit!"))
    gtk.main()

if __name__ == "__main__":
    main()
