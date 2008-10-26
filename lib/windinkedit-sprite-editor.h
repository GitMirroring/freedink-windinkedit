#ifndef WINDINKEDIT_SPRITE_EDITOR_H
#define WINDINKEDIT_SPRITE_EDITOR_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <glib-object.h>
#include "SDL.h"
#include "rect.h"

#define WINDINKEDIT_TYPE_SPRITE_EDITOR         (windinkedit_sprite_editor_get_type ())
#define WINDINKEDIT_SPRITE_EDITOR(obj)         (G_TYPE_CHECK_INSTANCE_CAST ((obj), WINDINKEDIT_TYPE_SPRITE_EDITOR, WindinkeditSpriteEditor))
#define WINDINKEDIT_SPRITE_EDITOR_CLASS(klass) (G_TYPE_CHECK_CLASS_CAST ((klass), WINDINKEDIT_TYPE_SPRITE_EDITOR, WindinkeditSpriteEditorClass))
#define WINDINKEDIT_IS_SPRITE_EDITOR(obj)	    (G_TYPE_CHECK_INSTANCE_TYPE ((obj), WINDINKEDIT_TYPE_SPRITE_EDITOR))
#define WINDINKEDIT_IS_SPRITE_EDITOR_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), WINDINKEDIT_TYPE_SPRITE_EDITOR))
#define WINDINKEDIT_SPRITE_EDITOR_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), WINDINKEDIT_TYPE_SPRITE_EDITOR, WindinkeditSpriteEditorClass))

#ifndef __TYPEDEF_WINDINKEDIT_SPRITE_EDITOR__
#define __TYPEDEF_WINDINKEDIT_SPRITE_EDITOR__
  typedef struct _WindinkeditSpriteEditor WindinkeditSpriteEditor;
#endif
  typedef struct _WindinkeditSpriteEditorClass WindinkeditSpriteEditorClass;
  typedef struct _WindinkeditSpriteEditorPrivate WindinkeditSpriteEditorPrivate;
  
  struct _WindinkeditSpriteEditor {
    GObject parent;
    /*< private >*/
    WindinkeditSpriteEditorPrivate* _priv;
  };

  struct _WindinkeditSpriteEditorClass {
    GObjectClass parent;
    guint progress_signal_id;
  };

  /* used by WINDINKEDIT_TYPE_SPRITE_EDITOR */
  GType windinkedit_sprite_editor_get_type (void);


  /* API. */
  void windinkedit_sprite_editor_DrawSprite(WindinkeditSpriteEditor* self);
  void windinkedit_sprite_editor_DrawHardness(WindinkeditSpriteEditor* self);
  void windinkedit_sprite_editor_Save(WindinkeditSpriteEditor* self);
  void windinkedit_sprite_editor_SetHardness(WindinkeditSpriteEditor* self, int left, int top, int right, int bottom);
  void windinkedit_sprite_editor_SetDepth(WindinkeditSpriteEditor* self, int x, int y);
  
#ifdef __cplusplus
}
#endif

#endif
