/* GLIB - Library of useful routines for C programming
 * GLib 2's printf calls
 *
 * Copyright (C) 2026 The CGTK authors
 *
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

#include <config.h>

#include <limits.h>
#include <stdarg.h>
#include <stdio.h>

#include "glib.h"
#include "gprintf.h"

gint
g_printf (const gchar *format,
          ...)
{
  va_list args;
  gint n;

  va_start (args, format);
  n = g_vprintf (format, args);
  va_end (args);

  return n;
}

gint
g_fprintf (FILE        *file,
           const gchar *format,
           ...)
{
  va_list args;
  gint n;

  va_start (args, format);
  n = g_vfprintf (file, format, args);
  va_end (args);

  return n;
}

gint
g_sprintf (gchar       *string,
           const gchar *format,
           ...)
{
  va_list args;
  gint n;

  va_start (args, format);
  n = g_vsprintf (string, format, args);
  va_end (args);

  return n;
}

gint
g_vprintf (const gchar *format,
           va_list      args)
{
  g_return_val_if_fail (format != NULL, -1);

  return vprintf (format, args);
}

gint
g_vfprintf (FILE        *file,
            const gchar *format,
            va_list      args)
{
  g_return_val_if_fail (file != NULL, -1);
  g_return_val_if_fail (format != NULL, -1);

  return vfprintf (file, format, args);
}

gint
g_vsprintf (gchar       *string,
            const gchar *format,
            va_list      args)
{
  g_return_val_if_fail (string != NULL, -1);
  g_return_val_if_fail (format != NULL, -1);

  return vsprintf (string, format, args);
}

/* Measured first and then written, so a %c of a zero byte is counted
 * as the text it is and the length returned is the real one.
 */
gint
g_vasprintf (gchar      **string,
             const gchar *format,
             va_list      args)
{
  va_list copy;
  gint n;

  g_return_val_if_fail (string != NULL, -1);

  *string = NULL;
  g_return_val_if_fail (format != NULL, -1);

  va_copy (copy, args);
  n = vsnprintf (NULL, 0, format, copy);
  va_end (copy);
  if (n < 0 || n == INT_MAX)
    return -1;

  *string = g_malloc ((gsize) n + 1);
  vsnprintf (*string, (gsize) n + 1, format, args);

  return n;
}
