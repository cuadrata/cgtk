/* GLIB - Library of useful routines for C programming
 * Copyright (C) 1995-1997  Peter Mattis, Spencer Kimball and Josh MacDonald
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
 * Modified by the GLib Team and others 1997-1999. See the AUTHORS
 * file for a list of people on the GLib Team. See the ChangeLog
 * files for a list of changes. These files are distributed with
 * GLib at ftp://ftp.gtk.org/pub/gtk/.
 */

#undef G_LOG_DOMAIN

#include <stdio.h>
#include <string.h>
#include "glib.h"

int array[10000];
gboolean failed = FALSE;

#define TEST(m,cond)    G_STMT_START { failed = !(cond); \
if (failed) \
  { if (!m) \
      g_print ("\n(%s:%d) failed for: %s\n", __FILE__, __LINE__, ( # cond )); \
    else \
      g_print ("\n(%s:%d) failed for: %s: (%s)\n", __FILE__, __LINE__, ( # cond ), (gchar*)m); \
  } \
else \
  g_print ("."); fflush (stdout); \
} G_STMT_END

#define C2P(c)          ((gpointer) ((long) (c)))
#define P2C(p)          ((gchar) ((long) (p)))

#define GLIB_TEST_STRING "el dorado "
#define GLIB_TEST_STRING_5 "el do"

typedef struct {
        guint age;
        gchar name[40];
} GlibTestInfo;


static void
vprintf_into (GString *s, gboolean append, const gchar *fmt, ...)
{
  va_list args;

  va_start (args, fmt);
  if (append)
    g_string_append_vprintf (s, fmt, args);
  else
    g_string_vprintf (s, fmt, args);
  va_end (args);
}

int
main (int   argc,
      char *argv[])
{
  GStringChunk *string_chunk;

  gchar *tmp_string = NULL, *tmp_string_2;
  gint i;
  GString *string1, *string2;

  string_chunk = g_string_chunk_new (1024);

  for (i = 0; i < 100000; i ++)
    {
      tmp_string = g_string_chunk_insert (string_chunk, "hi pete");

      if (strcmp ("hi pete", tmp_string) != 0)
        g_error ("string chunks are broken.\n");
    }

  tmp_string_2 = g_string_chunk_insert_const (string_chunk, tmp_string);

  g_assert (tmp_string_2 != tmp_string &&
            strcmp(tmp_string_2, tmp_string) == 0);

  tmp_string = g_string_chunk_insert_const (string_chunk, tmp_string);

  g_assert (tmp_string_2 == tmp_string);

  g_string_chunk_free (string_chunk);

  string1 = g_string_new ("hi pete!");
  string2 = g_string_new ("");

  g_assert (string1 != NULL);
  g_assert (string2 != NULL);
  g_assert (strlen (string1->str) == (size_t) string1->len);
  g_assert (strlen (string2->str) == (size_t) string2->len);
  g_assert (string2->len == 0);
  g_assert (strcmp ("hi pete!", string1->str) == 0);
  g_assert (strcmp ("", string2->str) == 0);

  for (i = 0; i < 10000; i++)
    g_string_append_c (string1, 'a'+(i%26));

  g_assert((strlen("hi pete!") + 10000) == string1->len);
  g_assert((strlen("hi pete!") + 10000) == strlen(string1->str));

  /* MSVC and LCC use the same run-time C library, which doesn't like
     the %10000.10000f format... */
  g_string_sprintf (string2, "%s|%0100d|%s|%s|%0*d|%*.*f|%10000.10000f",
                    "this pete guy sure is a wuss, like he's the number ",
                    1,
                    " wuss. everyone agrees.\n",
                    string1->str,
                    10, 666, 15, 15, 666.666666666, 666.666666666);

  /* GLib 2's names for the two above, and bytes appended by count */
  g_string_printf (string2, "%d", 12);
  g_string_append_printf (string2, "%s", "34");
  g_assert (strcmp (string2->str, "1234") == 0);
  g_string_append_len (string2, "56789", 2);
  g_string_append_len (string2, "a\0b", 3);
  g_string_append_len (string2, "end", -1);
  g_string_append_len (string2, NULL, 0);
  g_assert (string2->len == 12 && memcmp (string2->str, "123456a\0bend", 13) == 0);

  /* More of GLib 2's GString: a length-counted start, an insert in
   * the middle, at the end and of its own text, and a size set by hand.
   */
  {
    GString *s = g_string_new_len ("ab\0cd", 5);
    g_assert (s->len == 5 && memcmp (s->str, "ab\0cd", 6) == 0);
    g_assert (s->allocated_len > s->len);
    g_string_insert_len (s, 2, "XY", -1);
    g_assert (s->len == 7 && memcmp (s->str, "abXY\0cd", 8) == 0);
    g_string_insert_len (s, -1, "!?", 1);
    g_assert (s->len == 8 && memcmp (s->str, "abXY\0cd!", 9) == 0);
    g_string_insert_len (s, 0, s->str + 2, 2);
    g_assert (s->len == 10 && memcmp (s->str, "XYabXY\0cd!", 11) == 0);
    g_string_set_size (s, 3);
    g_assert (s->len == 3 && strcmp (s->str, "XYa") == 0);
    g_string_set_size (s, 300);
    g_assert (s->len == 300 && s->str[300] == 0 && s->allocated_len > 300);
    memset (s->str, 'z', 300);
    g_assert (strlen (s->str) == 300);
    g_string_free (s, TRUE);

    s = g_string_new_len (NULL, 0);
    g_assert (s->len == 0 && s->str[0] == 0);
    g_string_free (s, TRUE);
    s = g_string_new_len ("whole", -1);
    g_assert (strcmp (s->str, "whole") == 0);

    /* The buffer grown by hand, the way a GLib 2 program may do it */
    s->str = g_realloc (s->str, 64);
    s->allocated_len = 64;
    g_string_append (s, " string, appended to");
    g_assert (strcmp (s->str, "whole string, appended to") == 0);
    g_string_free (s, TRUE);

    s = g_string_new ("x");
    vprintf_into (s, FALSE, "%d-%s", 7, "up");
    g_assert (strcmp (s->str, "7-up") == 0);
    vprintf_into (s, TRUE, "/%c", 'z');
    g_assert (strcmp (s->str, "7-up/z") == 0);
    g_string_free (s, TRUE);
  }

  /* The text outlives the string where it was asked to: it is what
   * g_string_free() returns, and nothing is returned otherwise.
   */
  tmp_string = string1->str;
  g_assert (g_string_free (string1, FALSE) == tmp_string);
  g_assert (strncmp (tmp_string, "hi pete!", 8) == 0);
  g_free (tmp_string);
  g_assert (g_string_free (string2, TRUE) == NULL);

  return 0;
}
