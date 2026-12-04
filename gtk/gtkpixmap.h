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

#ifndef __GTK_PIXMAP_H__
#define __GTK_PIXMAP_H__


#include <gdk/gdk.h>
#include <gtk/gtkmisc.h>


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


#define GTK_TYPE_PIXMAP                  (gtk_pixmap_get_type ())
#define GTK_PIXMAP(obj)                  (GTK_CHECK_CAST ((obj), GTK_TYPE_PIXMAP, GtkPixmap))
#define GTK_PIXMAP_CLASS(klass)          (GTK_CHECK_CLASS_CAST ((klass), GTK_TYPE_PIXMAP, GtkPixmapClass))
#define GTK_IS_PIXMAP(obj)               (GTK_CHECK_TYPE ((obj), GTK_TYPE_PIXMAP))
#define GTK_IS_PIXMAP_CLASS(klass)       (GTK_CHECK_CLASS_TYPE ((klass), GTK_TYPE_PIXMAP))


typedef struct _GtkPixmap       GtkPixmap;
typedef struct _GtkPixmapClass  GtkPixmapClass;

struct _GtkPixmap
{
  GtkMisc misc;

  GdkPixmap *pixmap;
  GdkBitmap *mask;

  GdkPixmap *pixmap_insensitive;
  guint build_insensitive : 1;

  /* For gtk_pixmap_set_rgba(): the picture as it was given, the size
   * it is shown at, and what is drawn, which is the picture at that
   * size for the scale of the window it is on, as it is and as it is
   * when insensitive, made when first wanted.
   */
  guchar *rgba;
  gint rgba_width;
  gint rgba_height;
  gint shown_width;
  gint shown_height;
  guchar *rgba_shown;
  guchar *rgba_insensitive;
  gint rgba_scale;
};

struct _GtkPixmapClass
{
  GtkMiscClass parent_class;
};


GtkType    gtk_pixmap_get_type   (void);
GtkWidget* gtk_pixmap_new        (GdkPixmap  *pixmap,
                                  GdkBitmap  *mask);
void       gtk_pixmap_set        (GtkPixmap  *pixmap,
                                  GdkPixmap  *val,
                                  GdkBitmap  *mask);
void       gtk_pixmap_get        (GtkPixmap  *pixmap,
                                  GdkPixmap **val,
                                  GdkBitmap **mask);

void       gtk_pixmap_set_build_insensitive (GtkPixmap *pixmap,
                                             guint build);

/* A picture with transparency of its own, in place of a pixmap and a
 * mask: width by height of premultiplied RGBA, as gdk_png_load() and
 * gdk_svg_render() give them, of which the widget keeps a copy.
 *
 * A pixmap is cut out by a mask of one bit, and its edges are smooth
 * only over the one colour it was made for. This is laid over
 * whatever is behind it each time it is drawn, so its edges are
 * right on a button that changes colour under the pointer and on a
 * theme's gradient alike.
 *
 * It is shown shown_width by shown_height of the toolkit's pixels, or
 * at its own size if either is 0 or less, and is made that size, for
 * the scale of the window it is on, by gdk_rgba_resize(). So a picture
 * larger than it is shown is sharp where the scale is 2: one of 48
 * pixels shown at 24 is drawn pixel for pixel there, and made half
 * its size where the scale is 1. Insensitive, it is drawn grey and
 * faint, unless gtk_pixmap_set_build_insensitive() says not to.
 *
 * gtk_pixmap_get() gives NULL for a widget that shows one.
 * gtk_pixmap_set() puts a pixmap in its place, and NULL pixels here
 * take it away.
 */
GtkWidget* gtk_pixmap_new_from_rgba (const guchar *pixels,
                                     gint          width,
                                     gint          height,
                                     gint          shown_width,
                                     gint          shown_height);
void       gtk_pixmap_set_rgba      (GtkPixmap    *pixmap,
                                     const guchar *pixels,
                                     gint          width,
                                     gint          height,
                                     gint          shown_width,
                                     gint          shown_height);


#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* __GTK_PIXMAP_H__ */
