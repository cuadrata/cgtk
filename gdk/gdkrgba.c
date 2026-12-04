/* GDK - The GIMP Drawing Kit
 * Pictures as pixels with alpha: another size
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
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include "config.h"

#include <string.h>

#include "gdk.h"

/* As for a picture that is read: no larger than this either way, nor
 * with more pixels than this. */
#define MAX_SIDE   32767
#define MAX_PIXELS (64 * 1024 * 1024)

/*
 * One line of n pixels made a line of m, each of the new pixels the
 * mean of what it covers of the old.
 *
 * Measured in units of which an old pixel is m and a new one n, both
 * lines are n * m long and every pixel starts and ends on a whole
 * number, so how much of an old pixel a new one covers is a whole
 * number too, and the n units of a new pixel are shared out exactly.
 * With the sides at most 32767 the numbers stay within 32 bits.
 *
 * A picture is done across and then down, and what is between the
 * two is kept 256 times as fine as a byte, so that the one rounding
 * that shows is the last: across() gives such values and down()
 * takes them. A line is a row or a column, its pixels step values
 * apart.
 */
static void
across (const guchar *src,
        gint          n,
        guint16      *dst,
        gint          m)
{
  gint i, j;

  for (i = 0; i < m; i++, dst += 4)
    {
      gint start = i * n, end = start + n;
      guint sum[4] = { 0, 0, 0, 0 };

      for (j = start / m; j * m < end; j++)
        {
          const guchar *p = src + j * 4;
          guint weight = MIN ((j + 1) * m, end) - MAX (j * m, start);

          sum[0] += p[0] * weight;
          sum[1] += p[1] * weight;
          sum[2] += p[2] * weight;
          sum[3] += p[3] * weight;
        }
      dst[0] = (sum[0] * 256 + n / 2) / n;
      dst[1] = (sum[1] * 256 + n / 2) / n;
      dst[2] = (sum[2] * 256 + n / 2) / n;
      dst[3] = (sum[3] * 256 + n / 2) / n;
    }
}

static void
down (const guint16 *src,
      gint           n,
      guchar        *dst,
      gint           m,
      gint           step)
{
  guint whole = (guint) n * 256;
  gint i, j;

  for (i = 0; i < m; i++, dst += step)
    {
      gint start = i * n, end = start + n;
      guint sum[4] = { 0, 0, 0, 0 };

      for (j = start / m; j * m < end; j++)
        {
          const guint16 *p = src + (gsize) j * step;
          guint weight = MIN ((j + 1) * m, end) - MAX (j * m, start);

          sum[0] += p[0] * weight;
          sum[1] += p[1] * weight;
          sum[2] += p[2] * weight;
          sum[3] += p[3] * weight;
        }
      dst[0] = (sum[0] + whole / 2) / whole;
      dst[1] = (sum[1] + whole / 2) / whole;
      dst[2] = (sum[2] + whole / 2) / whole;
      dst[3] = (sum[3] + whole / 2) / whole;
    }
}

/* A picture at another size: see gdk.h.
 */
guchar*
gdk_rgba_resize (const guchar *pixels,
                 gint          width,
                 gint          height,
                 gint          new_width,
                 gint          new_height)
{
  guint16 *rows;
  guchar *resized;
  gint x, y;

  g_return_val_if_fail (pixels != NULL, NULL);
  g_return_val_if_fail (width > 0 && height > 0, NULL);
  g_return_val_if_fail (new_width > 0 && new_height > 0, NULL);

  if (width > MAX_SIDE || height > MAX_SIDE ||
      new_width > MAX_SIDE || new_height > MAX_SIDE ||
      (gsize) new_width * new_height > MAX_PIXELS ||
      (gsize) new_width * height > MAX_PIXELS)
    return NULL;

  if (new_width == width && new_height == height)
    return g_memdup (pixels, (gsize) width * height * 4);

  rows = g_new (guint16, (gsize) new_width * height * 4);
  for (y = 0; y < height; y++)
    across (pixels + (gsize) y * width * 4, width,
            rows + (gsize) y * new_width * 4, new_width);

  resized = g_malloc ((gsize) new_width * new_height * 4);
  for (x = 0; x < new_width; x++)
    down (rows + x * 4, height, resized + x * 4, new_height, new_width * 4);
  g_free (rows);

  return resized;
}
