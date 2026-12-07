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

#include <errno.h>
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

int
main (int   argc,
      char *argv[])
{
  gchar *string;

  g_assert (g_ascii_strcasecmp ("FroboZZ", "frobozz") == 0);
  g_assert (g_ascii_strcasecmp ("FROBOZZ", "froboz") > 0);
  g_assert (g_ascii_strcasecmp ("", "") == 0);
  g_assert (g_ascii_strcasecmp ("a", "B") < 0);
  g_assert (g_ascii_strcasecmp ("\xc4", "\xe4") != 0);
  g_assert (g_ascii_strncasecmp ("FroboZZ", "frobozz", 7) == 0);
  g_assert (g_ascii_strncasecmp ("frobozz", "FROBNITZ", 4) == 0);
  g_assert (g_ascii_strncasecmp ("frobozz", "FROBNITZ", 5) > 0);
  g_assert (g_ascii_strncasecmp ("a", "B", 0) == 0);
  g_assert (g_ascii_tolower ('Q') == 'q' && g_ascii_tolower ('\xc4') == '\xc4');
  g_assert (g_ascii_toupper ('q') == 'Q' && g_ascii_toupper ('1') == '1');

  g_assert (g_strcasecmp ("FroboZZ", "frobozz") == 0);
  g_assert (g_strcasecmp ("frobozz", "frobozz") == 0);
  g_assert (g_strcasecmp ("frobozz", "FROBOZZ") == 0);
  g_assert (g_strcasecmp ("FROBOZZ", "froboz") != 0);
  g_assert (g_strcasecmp ("", "") == 0);
  g_assert (g_strcasecmp ("!#%&/()", "!#%&/()") == 0);
  g_assert (g_strcasecmp ("a", "b") < 0);
  g_assert (g_strcasecmp ("a", "B") < 0);
  g_assert (g_strcasecmp ("A", "b") < 0);
  g_assert (g_strcasecmp ("A", "B") < 0);
  g_assert (g_strcasecmp ("b", "a") > 0);
  g_assert (g_strcasecmp ("b", "A") > 0);
  g_assert (g_strcasecmp ("B", "a") > 0);
  g_assert (g_strcasecmp ("B", "A") > 0);

  g_assert(g_strdup(NULL) == NULL);
  string = g_strdup(GLIB_TEST_STRING);
  g_assert(string != NULL);
  g_assert(strcmp(string, GLIB_TEST_STRING) == 0);
  g_free(string);

  string = g_strconcat(GLIB_TEST_STRING, NULL);
  g_assert(string != NULL);
  g_assert(strcmp(string, GLIB_TEST_STRING) == 0);
  g_free(string);

  string = g_strconcat(GLIB_TEST_STRING, GLIB_TEST_STRING,
                       GLIB_TEST_STRING, NULL);
  g_assert(string != NULL);
  g_assert(strcmp(string, GLIB_TEST_STRING GLIB_TEST_STRING
                          GLIB_TEST_STRING) == 0);
  g_free(string);

  string = g_strdup_printf ("%05d %-5s", 21, "test");
  g_assert (string != NULL);
  g_assert (strcmp(string, "00021 test ") == 0);
  g_free (string);

  /* GLib 2's small helpers */
  {
    gchar buf[8], *end;
    GStrv strv = g_strsplit ("a:b", ":", 0);

    g_assert (g_strv_length (strv) == 2);
    g_strfreev (strv);

    g_assert (g_strcmp0 (NULL, NULL) == 0);
    g_assert (g_strcmp0 (NULL, "") < 0 && g_strcmp0 ("", NULL) > 0);
    g_assert (g_strcmp0 ("a", "b") < 0 && g_strcmp0 ("b", "a") > 0 && g_strcmp0 ("a", "a") == 0);

    g_assert (g_str_has_prefix ("frobozz", "fro") && g_str_has_prefix ("frobozz", ""));
    g_assert (g_str_has_prefix ("fro", "fro") && !g_str_has_prefix ("fr", "fro"));
    g_assert (!g_str_has_prefix ("frobozz", "bozz"));
    g_assert (g_str_has_suffix ("frobozz", "bozz") && g_str_has_suffix ("frobozz", ""));
    g_assert (g_str_has_suffix ("bozz", "bozz") && !g_str_has_suffix ("ozz", "bozz"));
    g_assert (!g_str_has_suffix ("frobozz", "fro"));

    memset (buf, 'x', sizeof buf);
    g_assert (g_strlcpy (buf, "abc", sizeof buf) == 3 && strcmp (buf, "abc") == 0);
    g_assert (g_strlcpy (buf, "abcdefghij", sizeof buf) == 10 && strcmp (buf, "abcdefg") == 0);
    g_assert (g_strlcpy (buf, "abcdefg", sizeof buf) == 7 && strcmp (buf, "abcdefg") == 0);
    buf[0] = 'q';
    g_assert (g_strlcpy (buf, "abc", 0) == 3 && buf[0] == 'q');
    g_assert (g_strlcpy (buf, "abc", 1) == 3 && buf[0] == 0);
    strcpy (buf, "ab");
    g_assert (g_strlcat (buf, "cd", sizeof buf) == 4 && strcmp (buf, "abcd") == 0);
    g_assert (g_strlcat (buf, "efghij", sizeof buf) == 10 && strcmp (buf, "abcdefg") == 0);
    g_assert (g_strlcat (buf, "k", sizeof buf) == 8 && strcmp (buf, "abcdefg") == 0);
    /* no end within the size given: nothing is written */
    memset (buf, 'x', sizeof buf);
    g_assert (g_strlcat (buf, "ab", 4) == 6 && buf[3] == 'x' && buf[4] == 'x');

    g_assert (g_ascii_strtoull ("0", NULL, 10) == 0);
    g_assert (g_ascii_strtoull ("  42abc", &end, 10) == 42 && strcmp (end, "abc") == 0);
    g_assert (g_ascii_strtoull ("18446744073709551615", NULL, 10) == G_MAXUINT64);
    errno = 0;
    g_assert (g_ascii_strtoull ("18446744073709551616", &end, 10) == G_MAXUINT64 &&
              errno == ERANGE && *end == 0);
    errno = 0;
    g_assert (g_ascii_strtoull ("0xFFffFFffFFffFFff", NULL, 0) == G_MAXUINT64 && errno == 0);
    g_assert (g_ascii_strtoull ("ff", NULL, 16) == 255 && g_ascii_strtoull ("0x1f", NULL, 16) == 31);
    g_assert (g_ascii_strtoull ("017", NULL, 0) == 15 && g_ascii_strtoull ("17", NULL, 0) == 17);
    g_assert (g_ascii_strtoull ("0x", &end, 16) == 0 && strcmp (end, "x") == 0);
    g_assert (g_ascii_strtoull ("z", NULL, 36) == 35 && g_ascii_strtoull ("19", &end, 8) == 1 && *end == '9');
    g_assert (g_ascii_strtoull ("-1", NULL, 10) == G_MAXUINT64);
    string = "none";
    g_assert (g_ascii_strtoull (string, &end, 10) == 0 && end == string);
    string = " +";
    g_assert (g_ascii_strtoull (string, &end, 10) == 0 && end == string);

    g_assert (g_ascii_strtoll ("-42", NULL, 10) == -42 && g_ascii_strtoll ("+42", NULL, 10) == 42);
    errno = 0;
    g_assert (g_ascii_strtoll ("9223372036854775807", NULL, 10) == G_MAXINT64 && errno == 0);
    g_assert (g_ascii_strtoll ("-9223372036854775808", NULL, 10) == G_MININT64 && errno == 0);
    g_assert (g_ascii_strtoll ("-0", NULL, 10) == 0 && errno == 0);
    g_assert (g_ascii_strtoll ("9223372036854775808", NULL, 10) == G_MAXINT64 && errno == ERANGE);
    errno = 0;
    g_assert (g_ascii_strtoll ("-9223372036854775809", NULL, 10) == G_MININT64 && errno == ERANGE);
    errno = 0;
    g_assert (g_ascii_strtoll ("99999999999999999999999", NULL, 10) == G_MAXINT64 && errno == ERANGE);

    string = g_strdup_printf ("%" G_GINT64_FORMAT " %" G_GUINT64_FORMAT " %" G_GSIZE_FORMAT
                              " %" G_GSSIZE_FORMAT " %" G_GINT16_FORMAT " %" G_GUINT32_FORMAT,
                              G_MININT64, G_MAXUINT64, (gsize) 7, (gssize) -7,
                              G_MININT16, G_MAXUINT32);
    g_assert (strcmp (string, "-9223372036854775808 18446744073709551615 7 -7 -32768 4294967295") == 0);
    g_free (string);
    g_assert (G_MAXUINT8 == 255 && G_MININT8 == -128 && G_MAXINT16 == 32767 && G_MAXUINT16 == 65535);
    g_assert (G_MININT32 == -2147483647 - 1 && G_MAXINT32 == 2147483647);
    g_assert (G_MAXSIZE == (gsize) -1 && G_MAXUINT == (guint) -1 && G_MAXULONG == (gulong) -1);
    g_assert (G_LIKELY (1) && !G_UNLIKELY (0));
    /* Within a length, and stopping at the end of the text */
    g_assert (strcmp (g_strstr_len ("hello world", -1, "o w"), "o world") == 0);
    {
      const gchar *hay = "abcabc\0abd";

      g_assert (g_strstr_len (hay, 6, "cab") == hay + 2);
      g_assert (g_strstr_len (hay, 5, "abc") == hay);
      g_assert (g_strstr_len (hay + 1, 5, "abc") == hay + 3);
      g_assert (g_strstr_len (hay + 1, 4, "abc") == NULL);
      g_assert (g_strstr_len (hay, 10, "abd") == NULL);
      g_assert (g_strstr_len (hay, 0, "") == hay);
      g_assert (g_strstr_len (hay, 2, "abc") == NULL);
    }

    /* ASCII classes, whatever the locale, and nothing above 127 */
    g_assert (g_ascii_isalpha ('a') && g_ascii_isalpha ('Z') && !g_ascii_isalpha ('1'));
    g_assert (g_ascii_isdigit ('7') && !g_ascii_isdigit ('x'));
    g_assert (g_ascii_isxdigit ('f') && g_ascii_isxdigit ('F') && !g_ascii_isxdigit ('g'));
    g_assert (g_ascii_isalnum ('q') && g_ascii_isalnum ('0') && !g_ascii_isalnum ('_'));
    g_assert (g_ascii_isspace (' ') && g_ascii_isspace ('\t') && g_ascii_isspace ('\v')
              && !g_ascii_isspace ('x'));
    g_assert (g_ascii_isupper ('Q') && !g_ascii_isupper ('q'));
    g_assert (g_ascii_islower ('q') && !g_ascii_islower ('Q'));
    g_assert (g_ascii_ispunct ('!') && g_ascii_ispunct ('~') && !g_ascii_ispunct (' '));
    g_assert (g_ascii_iscntrl ('\n') && g_ascii_iscntrl (127) && !g_ascii_iscntrl (' '));
    g_assert (g_ascii_isprint (' ') && !g_ascii_isprint ('\n'));
    g_assert (g_ascii_isgraph ('#') && !g_ascii_isgraph (' '));
    {
      gint c, n = 0;

      for (c = 128; c < 256; c++)
        n += g_ascii_table[c] != 0 || g_ascii_isalpha ((gchar) c);
      g_assert (n == 0);
      c = 'a';
      n = 0;
      while (g_ascii_isalpha (c++))
        n++;
      g_assert (n == 26);
    }

    /* The function's name, for messages */
    g_assert (strcmp (G_STRFUNC, "main") == 0);
  }

  return 0;
}
