/* GLIB - Library of useful routines for C programming
 * Checks GLib 2's printf calls, included as GLib 2 code includes them.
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

#include <stdio.h>
#include <string.h>
#include <glib/gprintf.h>

static gint
vasprintf_into (gchar **string, const gchar *format, ...)
{
  va_list args;
  gint n;

  va_start (args, format);
  n = g_vasprintf (string, format, args);
  va_end (args);

  return n;
}

int
main (int   argc,
      char *argv[])
{
  gchar buf[64], *s, *big;
  FILE *f;
  gint n;

  g_assert (g_sprintf (buf, "%d-%s-%c", 42, "abc", 'z') == 8);
  g_assert (strcmp (buf, "42-abc-z") == 0);

  /* A zero byte by %c is counted, not taken for the end */
  n = vasprintf_into (&s, "a%cb", 0);
  g_assert (n == 3 && s[0] == 'a' && s[1] == 0 && s[2] == 'b' && s[3] == 0);
  g_free (s);

  n = vasprintf_into (&s, "%s", "");
  g_assert (n == 0 && s != NULL && *s == 0);
  g_free (s);

  big = g_strnfill (5000, 'x');
  n = vasprintf_into (&s, "[%s]", big);
  g_assert (n == 5002 && s[0] == '[' && s[5001] == ']' && strlen (s) == 5002);
  g_free (s);
  g_free (big);

  f = tmpfile ();
  g_assert (f != NULL);
  g_assert (g_fprintf (f, "%05.1f|%x", 3.5, 255) == 8);
  rewind (f);
  memset (buf, 0, sizeof buf);
  g_assert (fread (buf, 1, sizeof buf - 1, f) == 8 && strcmp (buf, "003.5|ff") == 0);
  fclose (f);

  g_assert (g_printf ("%s", "") == 0);

  return 0;
}
