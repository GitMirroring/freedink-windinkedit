#!/bin/env python

import gtk
import gnome
import gnome.ui, gtk.glade

def main():
    gnome_program = gnome.init('windinkedit', '1.4.1')
    xml = gtk.glade.XML('windinkedit.glade')
    app = xml.get_widget('app1')
    app.connect("destroy", gtk.main_quit)
    app.show_all()
    gtk.main()

if __name__ == "__main__":
    main()
