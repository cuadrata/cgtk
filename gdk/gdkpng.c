/* GTK - The GIMP Toolkit
 * PNG files, read into pixels and written from them with libpng
 *
 * Copyright (C) 2026 The CGTK authors
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include "config.h"

#include <setjmp.h>
#include <string.h>
#include <png.h>

#include "gdk.h"

/* An image larger than this either way, or with more pixels than
 * this, is refused: a file of a few bytes can say it is of any size,
 * and the pixels are four bytes each. */
#define MAX_SIDE   32767
#define MAX_PIXELS (64 * 1024 * 1024)

GQuark
gdk_png_error_quark (void)
{
  static GQuark quark = 0;

  if (!quark)
    quark = g_quark_from_static_string ("gdk-png-error-quark");

  return quark;
}

/* The pixels of a PNG file that is in memory: a byte each of red,
 * green, blue and alpha, in rows of width * 4 bytes from the top.
 * Whatever the file has, 16 bits a channel, a palette, grey or
 * interlaced, comes out so. A file keeps its colours straight, not
 * multiplied by the alpha, and they are multiplied here unless they
 * are wanted as they are.
 */
static guchar*
png_read (const guchar  *data,
          gsize          length,
          gint          *width,
          gint          *height,
          gboolean       straight,
          GError       **error)
{
  png_image image;
  guchar *pixels, *p;
  gsize n;

  memset (&image, 0, sizeof image);
  image.version = PNG_IMAGE_VERSION;
  if (!png_image_begin_read_from_memory (&image, data, length))
    {
      g_set_error (error, GDK_PNG_ERROR, GDK_PNG_ERROR_FAILED, "%s", image.message);
      png_image_free (&image);
      return NULL;
    }
  n = (gsize) image.width * image.height;
  if (image.width == 0 || image.height == 0 ||
      image.width > MAX_SIDE || image.height > MAX_SIDE || n > MAX_PIXELS)
    {
      g_set_error (error, GDK_PNG_ERROR, GDK_PNG_ERROR_TOO_LARGE,
                   "The image is too large (%lu by %lu)",
                   (gulong) image.width, (gulong) image.height);
      png_image_free (&image);
      return NULL;
    }

  image.format = PNG_FORMAT_RGBA;
  pixels = g_malloc (n * 4);
  if (!png_image_finish_read (&image, NULL, pixels, 0, NULL))
    {
      g_set_error (error, GDK_PNG_ERROR, GDK_PNG_ERROR_FAILED, "%s", image.message);
      png_image_free (&image);
      g_free (pixels);
      return NULL;
    }

  if (!straight)
    for (p = pixels; n > 0; n--, p += 4)
      if (p[3] != 255)
        {
          p[0] = (p[0] * p[3] + 127) / 255;
          p[1] = (p[1] * p[3] + 127) / 255;
          p[2] = (p[2] * p[3] + 127) / 255;
        }

  *width = image.width;
  *height = image.height;

  return pixels;
}

static guchar*
png_read_file (const gchar  *filename,
               gint         *width,
               gint         *height,
               gboolean      straight,
               GError      **error)
{
  gchar *contents;
  guchar *pixels;
  gsize length;

  if (!g_file_get_contents (filename, &contents, &length, error))
    return NULL;
  pixels = png_read ((const guchar *) contents, length, width, height, straight, error);
  g_free (contents);

  return pixels;
}

/* The pixels of a PNG file that is in memory, as
 * gdk_draw_rgba_image_scaled() takes them: the colours premultiplied
 * by the alpha. NULL with the error set if it is no PNG file, is
 * damaged, or is too large; g_free() otherwise.
 */
guchar*
gdk_png_load_from_data (const guchar  *data,
                        gsize          length,
                        gint          *width,
                        gint          *height,
                        GError       **error)
{
  g_return_val_if_fail (data != NULL, NULL);
  g_return_val_if_fail (width != NULL && height != NULL, NULL);

  return png_read (data, length, width, height, FALSE, error);
}

/* The same of a file. A file that cannot be read is a G_FILE_ERROR,
 * and one that is read and is not a picture a GDK_PNG_ERROR.
 */
guchar*
gdk_png_load (const gchar  *filename,
              gint         *width,
              gint         *height,
              GError      **error)
{
  g_return_val_if_fail (filename != NULL, NULL);
  g_return_val_if_fail (width != NULL && height != NULL, NULL);

  return png_read_file (filename, width, height, FALSE, error);
}

/* The same two with straight alpha: the colours as the file has them,
 * not multiplied by the alpha, to the bit, for a program that lays
 * its pictures over one another itself and reckons that way, or hands
 * them to something that does. They are not for
 * gdk_draw_rgba_image_scaled(). What colour a pixel that is wholly
 * clear has is whatever the file says.
 */
guchar*
gdk_png_load_from_data_straight (const guchar  *data,
                                 gsize          length,
                                 gint          *width,
                                 gint          *height,
                                 GError       **error)
{
  g_return_val_if_fail (data != NULL, NULL);
  g_return_val_if_fail (width != NULL && height != NULL, NULL);

  return png_read (data, length, width, height, TRUE, error);
}

guchar*
gdk_png_load_straight (const gchar  *filename,
                       gint         *width,
                       gint         *height,
                       GError      **error)
{
  g_return_val_if_fail (filename != NULL, NULL);
  g_return_val_if_fail (width != NULL && height != NULL, NULL);

  return png_read_file (filename, width, height, TRUE, error);
}

/* Writing. What libpng has written so far, and why it stopped. */
typedef struct
{
  GByteArray *bytes;
  gchar       message[160];
} PngWriter;

static void
png_writer_write (png_structp png, png_bytep data, png_size_t length)
{
  PngWriter *writer = png_get_io_ptr (png);

  g_byte_array_append (writer->bytes, data, length);
}

static void
png_writer_flush (png_structp png)
{
}

static void
png_writer_error (png_structp png, png_const_charp message)
{
  PngWriter *writer = png_get_error_ptr (png);

  g_snprintf (writer->message, sizeof writer->message, "%s", message);
  longjmp (png_jmpbuf (png), 1);
}

static void
png_writer_warning (png_structp png, png_const_charp message)
{
}

/* A PNG file of the pixels: eight bits a channel, with an alpha
 * channel if any pixel is not opaque and without one if all are. A
 * file keeps its colours straight, so those that came multiplied by
 * the alpha are divided by it: read again, they are the pixels that
 * were written, to the bit.
 */
static guchar*
png_write (const guchar  *pixels,
           gint           width,
           gint           height,
           gboolean       straight,
           gsize         *length,
           GError       **error)
{
  PngWriter writer;
  png_structp png;
  png_infop info;
  guchar *volatile row = NULL;
  guchar *data;
  gboolean alpha = FALSE;
  gsize n, i;
  gint x, y;

  if (width > MAX_SIDE || height > MAX_SIDE || (gsize) width * height > MAX_PIXELS)
    {
      g_set_error (error, GDK_PNG_ERROR, GDK_PNG_ERROR_TOO_LARGE,
                   "The image is too large (%d by %d)", width, height);
      return NULL;
    }

  for (i = 3, n = (gsize) width * height * 4; i < n && !alpha; i += 4)
    alpha = pixels[i] != 255;

  writer.bytes = g_byte_array_new ();
  writer.message[0] = 0;
  png = png_create_write_struct (PNG_LIBPNG_VER_STRING, &writer, png_writer_error, png_writer_warning);
  info = png ? png_create_info_struct (png) : NULL;
  if (!info || setjmp (png_jmpbuf (png)))
    {
      g_set_error (error, GDK_PNG_ERROR, GDK_PNG_ERROR_FAILED, "%s",
                   writer.message[0] ? writer.message : "libpng could not be started");
      if (png)
        png_destroy_write_struct (&png, &info);
      g_byte_array_free (writer.bytes, TRUE);
      g_free (row);
      return NULL;
    }

  png_set_write_fn (png, &writer, png_writer_write, png_writer_flush);
  png_set_IHDR (png, info, width, height, 8,
                alpha ? PNG_COLOR_TYPE_RGB_ALPHA : PNG_COLOR_TYPE_RGB,
                PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
  png_write_info (png, info);

  row = g_malloc ((gsize) width * 4);
  for (y = 0; y < height; y++)
    {
      const guchar *p = pixels + (gsize) y * width * 4;
      guchar *q = row;

      for (x = 0; x < width; x++, p += 4)
        {
          if (straight || p[3] == 255 || p[3] == 0)
            {
              q[0] = p[0], q[1] = p[1], q[2] = p[2];
            }
          else
            {
              /* a colour is no more than its alpha: one that is, in
               * pixels that were not made so, is as much as it can be */
              q[0] = MIN ((p[0] * 255 + p[3] / 2) / p[3], 255);
              q[1] = MIN ((p[1] * 255 + p[3] / 2) / p[3], 255);
              q[2] = MIN ((p[2] * 255 + p[3] / 2) / p[3], 255);
            }
          q += 3;
          if (alpha)
            *q++ = p[3];
        }
      png_write_row (png, row);
    }
  png_write_end (png, info);
  png_destroy_write_struct (&png, &info);
  g_free (row);

  *length = writer.bytes->len;
  data = writer.bytes->data;
  g_byte_array_free (writer.bytes, FALSE);

  return data;
}

static gboolean
png_write_file (const gchar   *filename,
                const guchar  *pixels,
                gint           width,
                gint           height,
                gboolean       straight,
                GError       **error)
{
  gsize length;
  guchar *data = png_write (pixels, width, height, straight, &length, error);
  gboolean written;

  if (!data)
    return FALSE;
  written = g_file_set_contents (filename, (const gchar *) data, length, error);
  g_free (data);

  return written;
}

/* The bytes of a PNG file of the pixels, which are as
 * gdk_png_load() gives them: premultiplied. The caller's to g_free();
 * NULL with the error set if the picture is too large or libpng
 * fails.
 */
guchar*
gdk_png_save_to_data (const guchar  *pixels,
                      gint           width,
                      gint           height,
                      gsize         *length,
                      GError       **error)
{
  g_return_val_if_fail (pixels != NULL, NULL);
  g_return_val_if_fail (width > 0 && height > 0, NULL);
  g_return_val_if_fail (length != NULL, NULL);

  return png_write (pixels, width, height, FALSE, length, error);
}

/* The same into a file, which is the whole file or, if it cannot be
 * written, what was there before: a G_FILE_ERROR then.
 */
gboolean
gdk_png_save (const gchar   *filename,
              const guchar  *pixels,
              gint           width,
              gint           height,
              GError       **error)
{
  g_return_val_if_fail (filename != NULL, FALSE);
  g_return_val_if_fail (pixels != NULL, FALSE);
  g_return_val_if_fail (width > 0 && height > 0, FALSE);

  return png_write_file (filename, pixels, width, height, FALSE, error);
}

/* The same two of pixels with straight alpha, as
 * gdk_png_load_straight() gives them: they go into the file as they
 * are.
 */
guchar*
gdk_png_save_to_data_straight (const guchar  *pixels,
                               gint           width,
                               gint           height,
                               gsize         *length,
                               GError       **error)
{
  g_return_val_if_fail (pixels != NULL, NULL);
  g_return_val_if_fail (width > 0 && height > 0, NULL);
  g_return_val_if_fail (length != NULL, NULL);

  return png_write (pixels, width, height, TRUE, length, error);
}

gboolean
gdk_png_save_straight (const gchar   *filename,
                       const guchar  *pixels,
                       gint           width,
                       gint           height,
                       GError       **error)
{
  g_return_val_if_fail (filename != NULL, FALSE);
  g_return_val_if_fail (pixels != NULL, FALSE);
  g_return_val_if_fail (width > 0 && height > 0, FALSE);

  return png_write_file (filename, pixels, width, height, TRUE, error);
}
