/* GTK - The GIMP Toolkit
 * Copyright (C) 1995-1997 Peter Mattis, Spencer Kimball and Josh MacDonald
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, see
 * <https://www.gnu.org/licenses/>.
 */

/*
 * Modified by the GTK+ Team and others 1997-1999. See the AUTHORS
 * file for a list of people on the GTK+ Team. See the ChangeLog
 * files for a list of changes. These files are distributed with
 * GTK+ at ftp://ftp.gtk.org/pub/gtk/.
 */

#ifndef __GTK_TEXT_H__
#define __GTK_TEXT_H__


#include <gdk/gdk.h>
#include <gtk/gtkadjustment.h>
#include <gtk/gtkeditable.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


#define GTK_TYPE_TEXT                  (gtk_text_get_type ())
#define GTK_TEXT(obj)                  (GTK_CHECK_CAST ((obj), GTK_TYPE_TEXT, GtkText))
#define GTK_TEXT_CLASS(klass)          (GTK_CHECK_CLASS_CAST ((klass), GTK_TYPE_TEXT, GtkTextClass))
#define GTK_IS_TEXT(obj)               (GTK_CHECK_TYPE ((obj), GTK_TYPE_TEXT))
#define GTK_IS_TEXT_CLASS(klass)       (GTK_CHECK_CLASS_TYPE ((klass), GTK_TYPE_TEXT))

/* Lines drawn with a run of text, in its colour: any of these, for
 * gtk_text_insert_decorated().
 */
typedef enum
{
  GTK_TEXT_UNDERLINE     = 1 << 0,
  GTK_TEXT_STRIKETHROUGH = 1 << 1
} GtkTextDecoration;

typedef struct _GtkTextFont       GtkTextFont;
typedef struct _GtkPropertyMark   GtkPropertyMark;
typedef struct _GtkText           GtkText;
typedef struct _GtkTextClass      GtkTextClass;

struct _GtkPropertyMark
{
  /* Position in list. */
  GList* property;

  /* Offset into that property. */
  guint offset;

  /* Current index. */
  guint index;
};

struct _GtkText
{
  GtkEditable editable;

  GdkWindow *text_area;

  GtkAdjustment *hadj;
  GtkAdjustment *vadj;

  GdkGC *gc;

  GdkPixmap* line_wrap_bitmap;
  GdkPixmap* line_arrow_bitmap;

                      /* GAPPED TEXT SEGMENT */

  /* The text, a single segment of text a'la emacs, with a gap
   * where insertion occurs. */
  union { GdkWChar *wc; guchar  *ch; } text;
  /* The allocated length of the text segment. */
  guint text_len;
  /* The gap position, index into address where a char
   * should be inserted. */
  guint gap_position;
  /* The gap size, s.t. *(text + gap_position + gap_size) is
   * the first valid character following the gap. */
  guint gap_size;
  /* The last character position, index into address where a
   * character should be appeneded. Thus, text_end - gap_size
   * is the length of the actual data. */
  guint text_end;
                        /* LINE START CACHE */

  /* A cache of line-start information. Data is a LineParam*. */
  GList *line_start_cache;
  /* Index to the start of the first visible line. */
  guint first_line_start_index;
  /* The number of pixels cut off of the top line. */
  guint first_cut_pixels;
  /* First visible horizontal pixel. */
  guint first_onscreen_hor_pixel;
  /* First visible vertical pixel. */
  guint first_onscreen_ver_pixel;

                             /* FLAGS */

  /* True iff this buffer is wrapping lines, otherwise it scrolls
   * sideways, by its horizontal adjustment. */
  guint line_wrap : 1;
  guint word_wrap : 1;
  /* Always TRUE: the text is GdkWChar. */
  guint use_wchar : 1;

  /* Frozen, don't do updates. @@@ fixme */
  guint freeze_count;
                        /* TEXT PROPERTIES */

  /* A doubly-linked-list containing TextProperty objects. */
  GList *text_properties;
  /* The end of this list. */
  GList *text_properties_end;
  /* The first node before or on the point along with its offset to
   * the point and the buffer's current point. This is the only
   * PropertyMark whose index is guaranteed to remain correct
   * following a buffer insertion or deletion. */
  GtkPropertyMark point;

                          /* SCRATCH AREA */

  union { GdkWChar *wc; guchar *ch; } scratch_buffer;
  guint   scratch_buffer_len;

                           /* SCROLLING */

  gint last_ver_value;

                             /* CURSOR */

  gint            cursor_pos_x;       /* Position of cursor. */
  gint            cursor_pos_y;       /* Baseline of line cursor is drawn on. */
  GtkPropertyMark cursor_mark;        /* Where it is in the buffer. */
  GdkWChar        cursor_char;        /* Character to redraw. */
  gchar           cursor_char_offset; /* Distance from baseline of the font. */
  gint            cursor_virtual_x;   /* Where it would be if it could be. */
  gint            cursor_drawn_level; /* How many people have undrawn. */

                          /* Current Line */

  GList *current_line;

                           /* Tab Stops */

  GList *tab_stops;
  gint default_tab_width;

  GtkTextFont *current_font;    /* Text font for current style */

  /* Timer used for auto-scrolling off ends */
  gint timer;

  guint button;                 /* currently pressed mouse button */
  GdkGC *bg_gc;                 /* gc for drawing background pixmap */

  /* The width in pixels of the widest line laid out, when lines are
   * not wrapped: what the horizontal adjustment spans. */
  guint max_line_width;
};

struct _GtkTextClass
{
  GtkEditableClass parent_class;

  void  (*set_scroll_adjustments)   (GtkText        *text,
                                     GtkAdjustment  *hadjustment,
                                     GtkAdjustment  *vadjustment);
};


GtkType    gtk_text_get_type        (void);
GtkWidget* gtk_text_new             (GtkAdjustment *hadj,
                                     GtkAdjustment *vadj);
void       gtk_text_set_editable    (GtkText       *text,
                                     gboolean       editable);
void       gtk_text_set_word_wrap   (GtkText       *text,
                                     gint           word_wrap);
void       gtk_text_set_line_wrap   (GtkText       *text,
                                     gint           line_wrap);
void       gtk_text_set_adjustments (GtkText       *text,
                                     GtkAdjustment *hadj,
                                     GtkAdjustment *vadj);
void       gtk_text_set_point       (GtkText       *text,
                                     guint          index);
guint      gtk_text_get_point       (GtkText       *text);
guint      gtk_text_get_length      (GtkText       *text);
void       gtk_text_freeze          (GtkText       *text);
void       gtk_text_thaw            (GtkText       *text);
void       gtk_text_insert          (GtkText       *text,
                                     GdkFont       *font,
                                     GdkColor      *fore,
                                     GdkColor      *back,
                                     const char    *chars,
                                     gint           length);
/* gtk_text_insert(), with the text underlined, struck through or
 * both. The lines are the run's as its font and colours are: text
 * typed into the run has them too.
 */
void       gtk_text_insert_decorated (GtkText          *text,
                                      GdkFont          *font,
                                      GdkColor         *fore,
                                      GdkColor         *back,
                                      GtkTextDecoration decoration,
                                      const char       *chars,
                                      gint              length);
/* The index of the character at a point of the text, given as an
 * event at the widget has it, or -1 where there is no character: past
 * the end of a line, below the last line, or while the text is frozen.
 * It is the character the point is on, where a click puts the cursor
 * at the nearest gap between two. With it a program that keeps where
 * its links are can tell which one the pointer is over.
 */
gint       gtk_text_xy_to_index     (GtkText       *text,
                                     gint           x,
                                     gint           y);
gint       gtk_text_backward_delete (GtkText       *text,
                                     guint          nchars);
gint       gtk_text_forward_delete  (GtkText       *text,
                                     guint          nchars);

#define GTK_TEXT_INDEX(t, index)        \
        ((index) < (t)->gap_position ? (t)->text.wc[index] : \
                                       (t)->text.wc[(index)+(t)->gap_size])

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* __GTK_TEXT_H__ */
