/* GTK - The GIMP Toolkit
 * Copyright (C) 1995-1997 Peter Mattis, Spencer Kimball and Josh MacDonald
 *
 * Insensitive pixmap building code by Eckehard Berns from GNOME Stock
 * Copyright (C) 1997, 1998 Free Software Foundation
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

#include "gtkcontainer.h"
#include "gtkpixmap.h"


static void gtk_pixmap_class_init (GtkPixmapClass  *klass);
static void gtk_pixmap_init       (GtkPixmap       *pixmap);
static gint gtk_pixmap_expose     (GtkWidget       *widget,
                                   GdkEventExpose  *event);
static void gtk_pixmap_finalize   (GtkObject       *object);
static void build_insensitive_pixmap (GtkPixmap *gtkpixmap);
static void gtk_pixmap_forget_rgba   (GtkPixmap *pixmap);

static GtkWidgetClass *parent_class;

GtkType
gtk_pixmap_get_type (void)
{
  static GtkType pixmap_type = 0;

  if (!pixmap_type)
    {
      static const GtkTypeInfo pixmap_info =
      {
        "GtkPixmap",
        sizeof (GtkPixmap),
        sizeof (GtkPixmapClass),
        (GtkClassInitFunc) gtk_pixmap_class_init,
        (GtkObjectInitFunc) gtk_pixmap_init,
        /* reserved_1 */ NULL,
        /* reserved_2 */ NULL,
        (GtkClassInitFunc) NULL,
      };

      pixmap_type = gtk_type_unique (GTK_TYPE_MISC, &pixmap_info);
    }

  return pixmap_type;
}

static void
gtk_pixmap_class_init (GtkPixmapClass *class)
{
  GtkObjectClass *object_class;
  GtkWidgetClass *widget_class;

  object_class = (GtkObjectClass*) class;
  widget_class = (GtkWidgetClass*) class;
  parent_class = gtk_type_class (gtk_widget_get_type ());

  object_class->finalize = gtk_pixmap_finalize;
  widget_class->expose_event = gtk_pixmap_expose;
}

static void
gtk_pixmap_init (GtkPixmap *pixmap)
{
  GTK_WIDGET_SET_FLAGS (pixmap, GTK_NO_WINDOW);

  pixmap->pixmap = NULL;
  pixmap->mask = NULL;
  pixmap->rgba = NULL;
  pixmap->rgba_shown = NULL;
  pixmap->rgba_insensitive = NULL;
}

GtkWidget*
gtk_pixmap_new (GdkPixmap *val,
                GdkBitmap *mask)
{
  GtkPixmap *pixmap;

  g_return_val_if_fail (val != NULL, NULL);

  pixmap = gtk_type_new (gtk_pixmap_get_type ());

  pixmap->build_insensitive = TRUE;
  gtk_pixmap_set (pixmap, val, mask);

  return GTK_WIDGET (pixmap);
}

static void
gtk_pixmap_finalize (GtkObject *object)
{
  gtk_pixmap_forget_rgba (GTK_PIXMAP (object));
  gtk_pixmap_set (GTK_PIXMAP (object), NULL, NULL);
  (* GTK_OBJECT_CLASS (parent_class)->finalize) (object);
}

void
gtk_pixmap_set (GtkPixmap *pixmap,
                GdkPixmap *val,
                GdkBitmap *mask)
{
  gint width;
  gint height;
  gint oldwidth;
  gint oldheight;

  g_return_if_fail (pixmap != NULL);
  g_return_if_fail (GTK_IS_PIXMAP (pixmap));

  /* A pixmap, or none, in place of a picture set with
   * gtk_pixmap_set_rgba(). */
  if (pixmap->rgba)
    {
      gtk_pixmap_forget_rgba (pixmap);
      if (!val)
        {
          GTK_WIDGET (pixmap)->requisition.width = 0;
          GTK_WIDGET (pixmap)->requisition.height = 0;
          if (GTK_WIDGET_VISIBLE (pixmap))
            gtk_widget_queue_resize (GTK_WIDGET (pixmap));
        }
    }

  if (pixmap->pixmap != val)
    {
      oldwidth = GTK_WIDGET (pixmap)->requisition.width;
      oldheight = GTK_WIDGET (pixmap)->requisition.height;
      if (pixmap->pixmap)
        gdk_pixmap_unref (pixmap->pixmap);
      if (pixmap->pixmap_insensitive)
        gdk_pixmap_unref (pixmap->pixmap_insensitive);
      pixmap->pixmap = val;
      pixmap->pixmap_insensitive = NULL;
      if (pixmap->pixmap)
        {
          gdk_pixmap_ref (pixmap->pixmap);
          gdk_window_get_size (pixmap->pixmap, &width, &height);
          GTK_WIDGET (pixmap)->requisition.width =
            width + GTK_MISC (pixmap)->xpad * 2;
          GTK_WIDGET (pixmap)->requisition.height =
            height + GTK_MISC (pixmap)->ypad * 2;
        }
      else
        {
          GTK_WIDGET (pixmap)->requisition.width = 0;
          GTK_WIDGET (pixmap)->requisition.height = 0;
        }
      if (GTK_WIDGET_VISIBLE (pixmap))
        {
          if ((GTK_WIDGET (pixmap)->requisition.width != oldwidth) ||
              (GTK_WIDGET (pixmap)->requisition.height != oldheight))
            gtk_widget_queue_resize (GTK_WIDGET (pixmap));
          else
            gtk_widget_queue_clear (GTK_WIDGET (pixmap));
        }
    }

  if (pixmap->mask != mask)
    {
      if (pixmap->mask)
        gdk_bitmap_unref (pixmap->mask);
      pixmap->mask = mask;
      if (pixmap->mask)
        gdk_bitmap_ref (pixmap->mask);
    }
}

static void
gtk_pixmap_forget_rgba (GtkPixmap *pixmap)
{
  g_free (pixmap->rgba);
  if (pixmap->rgba_shown != pixmap->rgba)
    g_free (pixmap->rgba_shown);
  g_free (pixmap->rgba_insensitive);
  pixmap->rgba = NULL;
  pixmap->rgba_shown = NULL;
  pixmap->rgba_insensitive = NULL;
}

GtkWidget*
gtk_pixmap_new_from_rgba (const guchar *pixels,
                          gint          width,
                          gint          height,
                          gint          shown_width,
                          gint          shown_height)
{
  GtkPixmap *pixmap;

  g_return_val_if_fail (pixels != NULL, NULL);
  g_return_val_if_fail (width > 0 && height > 0, NULL);

  pixmap = gtk_type_new (gtk_pixmap_get_type ());

  pixmap->build_insensitive = TRUE;
  gtk_pixmap_set_rgba (pixmap, pixels, width, height, shown_width, shown_height);

  return GTK_WIDGET (pixmap);
}

void
gtk_pixmap_set_rgba (GtkPixmap    *pixmap,
                     const guchar *pixels,
                     gint          width,
                     gint          height,
                     gint          shown_width,
                     gint          shown_height)
{
  GtkWidget *widget;
  gint oldwidth, oldheight;

  g_return_if_fail (pixmap != NULL);
  g_return_if_fail (GTK_IS_PIXMAP (pixmap));
  g_return_if_fail (pixels == NULL || (width > 0 && height > 0));

  widget = GTK_WIDGET (pixmap);
  oldwidth = widget->requisition.width;
  oldheight = widget->requisition.height;

  /* The picture there was goes, or the pixmap. One picture after
   * another of the same size, as the frames of something that moves
   * are, is a redraw and no more. */
  if (pixmap->rgba)
    gtk_pixmap_forget_rgba (pixmap);
  else
    gtk_pixmap_set (pixmap, NULL, NULL);

  if (pixels)
    {
      if (shown_width <= 0 || shown_height <= 0)
        {
          shown_width = width;
          shown_height = height;
        }

      pixmap->rgba = g_memdup (pixels, (gsize) width * height * 4);
      pixmap->rgba_width = width;
      pixmap->rgba_height = height;
      pixmap->shown_width = shown_width;
      pixmap->shown_height = shown_height;

      widget->requisition.width = shown_width + GTK_MISC (pixmap)->xpad * 2;
      widget->requisition.height = shown_height + GTK_MISC (pixmap)->ypad * 2;
    }
  else
    {
      widget->requisition.width = 0;
      widget->requisition.height = 0;
    }

  if (GTK_WIDGET_VISIBLE (pixmap))
    {
      if (widget->requisition.width != oldwidth || widget->requisition.height != oldheight)
        gtk_widget_queue_resize (widget);
      else
        gtk_widget_queue_clear (widget);
    }
}

/* What is drawn of a picture with alpha: the picture at the size it
 * is shown, in the pixels of a window of that scale; and that, grey
 * and half as opaque, for when the widget is insensitive. Both are
 * kept until the scale is another. NULL if it would be too large to
 * be a picture.
 */
static guchar*
gtk_pixmap_rgba_for (GtkPixmap *pixmap,
                     gint       scale,
                     gboolean   insensitive)
{
  gint width = pixmap->shown_width * scale, height = pixmap->shown_height * scale;
  guchar *p;
  gint i;

  if (pixmap->rgba_shown && pixmap->rgba_scale != scale)
    {
      if (pixmap->rgba_shown != pixmap->rgba)
        g_free (pixmap->rgba_shown);
      g_free (pixmap->rgba_insensitive);
      pixmap->rgba_shown = NULL;
      pixmap->rgba_insensitive = NULL;
    }
  if (!pixmap->rgba_shown)
    {
      if (width == pixmap->rgba_width && height == pixmap->rgba_height)
        pixmap->rgba_shown = pixmap->rgba;
      else
        pixmap->rgba_shown = gdk_rgba_resize (pixmap->rgba, pixmap->rgba_width, pixmap->rgba_height,
                                              width, height);
      pixmap->rgba_scale = scale;
    }
  if (!insensitive || !pixmap->rgba_shown)
    return pixmap->rgba_shown;

  if (!pixmap->rgba_insensitive)
    {
      pixmap->rgba_insensitive = p = g_memdup (pixmap->rgba_shown, (gsize) width * height * 4);
      for (i = 0; i < width * height; i++, p += 4)
        {
          /* as light as it was, in grey; the colours are multiplied
           * by the alpha, so halving them all halves that too */
          guint grey = (p[0] * 77 + p[1] * 150 + p[2] * 29) >> 8;

          p[0] = p[1] = p[2] = grey / 2;
          p[3] /= 2;
        }
    }

  return pixmap->rgba_insensitive;
}

void
gtk_pixmap_get (GtkPixmap  *pixmap,
                GdkPixmap **val,
                GdkBitmap **mask)
{
  g_return_if_fail (pixmap != NULL);
  g_return_if_fail (GTK_IS_PIXMAP (pixmap));

  if (val)
    *val = pixmap->pixmap;
  if (mask)
    *mask = pixmap->mask;
}

static gint
gtk_pixmap_expose (GtkWidget      *widget,
                   GdkEventExpose *event)
{
  GtkPixmap *pixmap;
  GtkMisc *misc;
  gint x, y;

  g_return_val_if_fail (widget != NULL, FALSE);
  g_return_val_if_fail (GTK_IS_PIXMAP (widget), FALSE);
  g_return_val_if_fail (event != NULL, FALSE);

  if (GTK_WIDGET_DRAWABLE (widget))
    {
      pixmap = GTK_PIXMAP (widget);
      misc = GTK_MISC (widget);

      x = (widget->allocation.x * (1.0 - misc->xalign) +
           (widget->allocation.x + widget->allocation.width
            - (widget->requisition.width - misc->xpad * 2)) *
           misc->xalign) + 0.5;
      y = (widget->allocation.y * (1.0 - misc->yalign) +
           (widget->allocation.y + widget->allocation.height
            - (widget->requisition.height - misc->ypad * 2)) *
           misc->yalign) + 0.5;

      if (pixmap->rgba)
        {
          /* Laid over what is there, so only where that has just been
           * drawn afresh: twice over the same ground would make its
           * edges heavier. */
          gint scale = gdk_window_get_scale_factor (widget->window);
          guchar *rgba = gtk_pixmap_rgba_for (pixmap, scale,
                                              GTK_WIDGET_STATE (widget) == GTK_STATE_INSENSITIVE &&
                                              pixmap->build_insensitive);

          if (rgba)
            {
              gdk_gc_set_clip_rectangle (widget->style->black_gc, &event->area);
              gdk_draw_rgba_image_scaled (widget->window, widget->style->black_gc, x, y,
                                          pixmap->shown_width, pixmap->shown_height, scale,
                                          rgba, pixmap->shown_width * scale * 4);
              gdk_gc_set_clip_rectangle (widget->style->black_gc, NULL);
            }
          return FALSE;
        }

      if (!pixmap->pixmap)
        return FALSE;

      if (pixmap->mask)
        {
          gdk_gc_set_clip_mask (widget->style->black_gc, pixmap->mask);
          gdk_gc_set_clip_origin (widget->style->black_gc, x, y);
        }

      if (GTK_WIDGET_STATE (widget) == GTK_STATE_INSENSITIVE
          && pixmap->build_insensitive)
        {
          if (!pixmap->pixmap_insensitive)
            build_insensitive_pixmap (pixmap);
          gdk_draw_pixmap (widget->window,
                           widget->style->black_gc,
                           pixmap->pixmap_insensitive,
                           0, 0, x, y, -1, -1);
        }
      else
        {
          gdk_draw_pixmap (widget->window,
                           widget->style->black_gc,
                           pixmap->pixmap,
                           0, 0, x, y, -1, -1);
        }

      if (pixmap->mask)
        {
          gdk_gc_set_clip_mask (widget->style->black_gc, NULL);
          gdk_gc_set_clip_origin (widget->style->black_gc, 0, 0);
        }
    }
  return FALSE;
}

void
gtk_pixmap_set_build_insensitive (GtkPixmap *pixmap, guint build)
{
  g_return_if_fail (pixmap != NULL);
  g_return_if_fail (GTK_IS_PIXMAP (pixmap));

  pixmap->build_insensitive = build;

  if (GTK_WIDGET_VISIBLE (pixmap))
    {
      gtk_widget_queue_clear (GTK_WIDGET (pixmap));
    }
}

static void
build_insensitive_pixmap(GtkPixmap *gtkpixmap)
{
  GdkGC *gc;
  GdkPixmap *pixmap = gtkpixmap->pixmap;
  GdkPixmap *insensitive;
  gint w, h, x, y;
  GdkGCValues vals;
  GdkVisual *visual;
  GdkImage *image;
  GdkColorContext *cc;
  GdkColor color;
  GdkColormap *cmap;
  gint32 red, green, blue;
  GtkStyle *style;
  GtkWidget *window;
  GdkColor c;
  int failed;

  window = GTK_WIDGET (gtkpixmap);

  g_return_if_fail(window != NULL);

  gdk_window_get_size(pixmap, &w, &h);
  image = gdk_image_get(pixmap, 0, 0, w, h);
  insensitive = gdk_pixmap_new(GTK_WIDGET (gtkpixmap)->window, w, h, -1);
  gc = gdk_gc_new (pixmap);

  visual = gtk_widget_get_visual(GTK_WIDGET(gtkpixmap));
  cmap = gtk_widget_get_colormap(GTK_WIDGET(gtkpixmap));
  cc = gdk_color_context_new(visual, cmap);

  if ((cc->mode != GDK_CC_MODE_TRUE) && (cc->mode != GDK_CC_MODE_MY_GRAY))
    {
      gdk_draw_image(insensitive, gc, image, 0, 0, 0, 0, w, h);

      style = gtk_widget_get_style(window);
      color = style->bg[0];
      gdk_gc_set_foreground (gc, &color);
      for (y = 0; y < h; y++)
        {
          for (x = y % 2; x < w; x += 2)
            {
              gdk_draw_point(insensitive, gc, x, y);
            }
        }
    }
  else
    {
      gdk_gc_get_values(gc, &vals);
      style = gtk_widget_get_style(window);

      color = style->bg[0];
      red = color.red;
      green = color.green;
      blue = color.blue;

      for (y = 0; y < h; y++)
        {
          for (x = 0; x < w; x++)
            {
              c.pixel = gdk_image_get_pixel(image, x, y);
              gdk_color_context_query_color(cc, &c);
              c.red = (((gint32)c.red - red) >> 1) + red;
              c.green = (((gint32)c.green - green) >> 1) + green;
              c.blue = (((gint32)c.blue - blue) >> 1) + blue;
              c.pixel = gdk_color_context_get_pixel(cc, c.red, c.green, c.blue,
                                                    &failed);
              gdk_image_put_pixel(image, x, y, c.pixel);
            }
        }

      for (y = 0; y < h; y++)
        {
          for (x = y % 2; x < w; x += 2)
            {
              c.pixel = gdk_image_get_pixel(image, x, y);
              gdk_color_context_query_color(cc, &c);
              c.red = (((gint32)c.red - red) >> 1) + red;
              c.green = (((gint32)c.green - green) >> 1) + green;
              c.blue = (((gint32)c.blue - blue) >> 1) + blue;
              c.pixel = gdk_color_context_get_pixel(cc, c.red, c.green, c.blue,
                                                    &failed);
              gdk_image_put_pixel(image, x, y, c.pixel);
            }
        }

      gdk_draw_image(insensitive, gc, image, 0, 0, 0, 0, w, h);
    }

  gtkpixmap->pixmap_insensitive = insensitive;

  gdk_image_destroy(image);
  gdk_color_context_free(cc);
  gdk_gc_destroy(gc);
}
