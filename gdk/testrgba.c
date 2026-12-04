/* GDK - The GIMP Drawing Kit
 * Checks gdk_rgba_resize(). Needs no display.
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gdk.h"

static gint failed;

#define CHECK(what) \
  do { if (!(what)) { printf ("line %d: %s\n", __LINE__, #what); failed++; } } while (0)

/* A picture of pixels that could have been read from a file: no
 * colour is more than its alpha. */
static guchar*
picture (gint width, gint height, guint seed)
{
  guchar *pixels = g_malloc (width * height * 4);
  gint i;

  srand (seed);
  for (i = 0; i < width * height * 4; i += 4)
    {
      gint alpha = rand () % 4 ? rand () % 256 : 255;

      pixels[i + 3] = alpha;
      pixels[i] = rand () % (alpha + 1);
      pixels[i + 1] = rand () % (alpha + 1);
      pixels[i + 2] = rand () % (alpha + 1);
    }

  return pixels;
}

/* All that a picture holds of one channel, each pixel counted as
 * area pixels: what resizing keeps, but for the rounding. */
static gdouble
total (const guchar *pixels, gint width, gint height, gint channel, gdouble area)
{
  gdouble sum = 0;
  gint i;

  for (i = 0; i < width * height; i++)
    sum += pixels[i * 4 + channel];

  return sum * area;
}

/* A picture of that size made another size and back is itself, where
 * the other size is so many times larger. */
static void
there_and_back (gint width, gint height, gint times_x, gint times_y)
{
  guchar *pixels = picture (width, height, width * 31 + height);
  guchar *larger = gdk_rgba_resize (pixels, width, height, width * times_x, height * times_y);
  guchar *back;
  gint x, y;

  CHECK (larger != NULL);
  /* each pixel is so many pixels, to the bit */
  for (y = 0; larger && y < height * times_y; y++)
    for (x = 0; x < width * times_x; x++)
      if (memcmp (larger + (y * width * times_x + x) * 4,
                  pixels + ((y / times_y) * width + x / times_x) * 4, 4) != 0)
        {
          printf ("%d by %d made %d by %d times larger: the pixel at %d, %d is wrong\n",
                  width, height, times_x, times_y, x, y);
          failed++;
          y = height * times_y;
          break;
        }
  back = gdk_rgba_resize (larger, width * times_x, height * times_y, width, height);
  CHECK (back != NULL && memcmp (back, pixels, width * height * 4) == 0);
  g_free (pixels);
  g_free (larger);
  g_free (back);
}

/* From any size to any other: a picture of one colour stays that
 * colour, no colour comes out greater than its alpha, and what the
 * picture holds in all is kept to within the rounding. */
static void
any_size (gint width, gint height, gint new_width, gint new_height)
{
  static const guchar colour[4] = { 10, 100, 0, 200 };
  guchar *pixels = g_malloc (width * height * 4), *resized;
  gdouble before, after, slack;
  gint i, channel;

  for (i = 0; i < width * height * 4; i += 4)
    memcpy (pixels + i, colour, 4);
  resized = gdk_rgba_resize (pixels, width, height, new_width, new_height);
  CHECK (resized != NULL);
  for (i = 0; resized && i < new_width * new_height * 4; i += 4)
    if (memcmp (resized + i, colour, 4) != 0)
      {
        printf ("%d by %d to %d by %d: one colour did not stay one colour\n",
                width, height, new_width, new_height);
        failed++;
        break;
      }
  g_free (pixels);
  g_free (resized);

  pixels = picture (width, height, width + height * 17 + new_width * 5 + new_height);
  resized = gdk_rgba_resize (pixels, width, height, new_width, new_height);
  CHECK (resized != NULL);
  for (i = 0; resized && i < new_width * new_height * 4; i += 4)
    if (resized[i] > resized[i + 3] || resized[i + 1] > resized[i + 3] || resized[i + 2] > resized[i + 3])
      {
        printf ("%d by %d to %d by %d: a colour is greater than its alpha\n",
                width, height, new_width, new_height);
        failed++;
        break;
      }
  /* A new pixel is out by half a step at most, and a little for what
   * was kept between across and down; counted in pixels of the old
   * picture, that is so much for each of them. */
  slack = 0.51 * width * height;
  for (channel = 0; resized && channel < 4; channel++)
    {
      before = total (pixels, width, height, channel, 1.0);
      after = total (resized, new_width, new_height, channel,
                     (gdouble) width * height / ((gdouble) new_width * new_height));
      if (before - after > slack || after - before > slack)
        {
          printf ("%d by %d to %d by %d: channel %d held %.1f and holds %.1f\n",
                  width, height, new_width, new_height, channel, before, after);
          failed++;
        }
    }
  g_free (pixels);
  g_free (resized);
}

int
main (void)
{
  static const guchar three[] = { 0, 0, 0, 0,   90, 90, 90, 90,   255, 255, 255, 255 };
  static const guchar four[] = { 10, 0, 0, 255,   20, 0, 0, 255,
                                 30, 0, 0, 255,   41, 0, 0, 255 };
  static const gint sizes[][4] = {
    { 7, 5, 13, 11 }, { 13, 11, 7, 5 }, { 100, 3, 7, 9 }, { 1, 1, 17, 4 }, { 17, 4, 1, 1 },
    { 64, 64, 48, 48 }, { 64, 64, 22, 22 }, { 48, 48, 64, 64 }, { 256, 256, 16, 16 },
    { 5, 300, 300, 5 }, { 31, 17, 31, 40 }, { 31, 17, 12, 17 }, { 3, 1000, 2, 999 }
  };
  guchar *pixels, *resized;
  guint i;

  /* its own size: a copy */
  pixels = picture (9, 4, 1);
  resized = gdk_rgba_resize (pixels, 9, 4, 9, 4);
  CHECK (resized != NULL && resized != pixels && memcmp (resized, pixels, 9 * 4 * 4) == 0);
  g_free (resized);
  g_free (pixels);

  /* three pixels in two: the first is two parts of the first and one
   * of the second, the other one of the second and two of the third */
  resized = gdk_rgba_resize (three, 3, 1, 2, 1);
  CHECK (resized && resized[0] == 30 && resized[3] == 30 && resized[4] == 200 && resized[7] == 200);
  g_free (resized);
  /* and the same down as across */
  resized = gdk_rgba_resize (three, 1, 3, 1, 2);
  CHECK (resized && resized[0] == 30 && resized[3] == 30 && resized[4] == 200 && resized[7] == 200);
  g_free (resized);

  /* four in one: their mean, rounded to the nearest */
  resized = gdk_rgba_resize (four, 2, 2, 1, 1);
  CHECK (resized && resized[0] == 25 && resized[1] == 0 && resized[3] == 255);
  g_free (resized);

  /* two in three: the one in the middle is half of each */
  resized = gdk_rgba_resize (four, 2, 1, 3, 1);
  CHECK (resized && resized[0] == 10 && resized[4] == 15 && resized[8] == 20);
  g_free (resized);

  there_and_back (5, 3, 2, 2);
  there_and_back (7, 2, 3, 1);
  there_and_back (1, 9, 4, 5);
  there_and_back (16, 16, 3, 3);

  for (i = 0; i < G_N_ELEMENTS (sizes); i++)
    any_size (sizes[i][0], sizes[i][1], sizes[i][2], sizes[i][3]);

  /* the largest sides there are, and what is larger than a picture may be */
  pixels = g_malloc0 (32767 * 4);
  resized = gdk_rgba_resize (pixels, 32767, 1, 1, 32767);
  CHECK (resized != NULL);
  g_free (resized);
  CHECK (gdk_rgba_resize (pixels, 32767, 1, 32768, 1) == NULL);
  CHECK (gdk_rgba_resize (pixels, 1, 1, 32767, 32767) == NULL);
  CHECK (gdk_rgba_resize (pixels, 32767, 1, 8192, 8193) == NULL);
  g_free (pixels);

  if (failed)
    printf ("%d failed\n", failed);

  return failed != 0;
}
