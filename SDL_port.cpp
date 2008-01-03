/**
 * Some system and generic functions

 * Copyright (C) 2003  Shawn Betts

 * This file is part of GNU FreeDink

 * GNU FreeDink is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2, or (at
 * your option) any later version.

 * GNU FreeDink is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details.

 * You should have received a copy of the GNU General Public License
 * along with program; see the file COPYING. If not, write to the Free
 * Software Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA
 * 02111-1307, USA.

 * $Header: /cvsroot/freedink/freedink.old/src/util.c,v 1.3 2004/01/16 19:55:45 Beuc Exp $
 */

#include "SDL_port.h"

void
CopyRect2 (SDL_Rect * dest, struct rect * src)
{
  dest->x = src->left;
  dest->y = src->top;
  dest->w = src->right - src->left;
  dest->h = src->bottom - src->top;
}

void
Blt (SDL_Surface * dest, struct rect * dest_rect, SDL_Surface * src, struct rect * src_rect)
{
  SDL_Rect *dest_r = NULL, *src_r = NULL;

  if (dest_rect)
    {
      dest_r = (SDL_Rect *) malloc (sizeof (SDL_Rect));
      CopyRect2 (dest_r, dest_rect);
    }

  if (src_rect)
    {
      src_r = (SDL_Rect *) malloc (sizeof (SDL_Rect));
      CopyRect2 (src_r, src_rect);
    }

  SDL_BlitSurface (src, src_r, dest, dest_r);

  if (dest_r)
    free (dest_r);
  if (src_r)
    free (src_r);
}

void
fill_rect (SDL_Surface * surface, struct rect * box, int color)
{
  SDL_Rect b;

  if (box)
    {
      CopyRect2 (&b, box);
      SDL_FillRect (surface, &b, color);
    }
  else
    {
      SDL_FillRect (surface, NULL, color);
    }
}
