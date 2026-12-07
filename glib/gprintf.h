/* GLIB - Library of useful routines for C programming
 * GLib 2's printf calls, under <glib/gprintf.h> as there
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

#ifndef __G_PRINTF_H__
#define __G_PRINTF_H__

#include <glib.h>
#include <stdio.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The C library's printf calls by GLib 2's names, each returning what
 * its C counterpart returns. g_vasprintf() puts a new string, to be
 * freed with g_free(), in *string and returns its length, or puts NULL
 * there and returns -1.
 */
gint g_printf    (const gchar *format,
                  ...) G_GNUC_PRINTF (1, 2);
gint g_fprintf   (FILE        *file,
                  const gchar *format,
                  ...) G_GNUC_PRINTF (2, 3);
gint g_sprintf   (gchar       *string,
                  const gchar *format,
                  ...) G_GNUC_PRINTF (2, 3);

gint g_vprintf   (const gchar *format,
                  va_list      args);
gint g_vfprintf  (FILE        *file,
                  const gchar *format,
                  va_list      args);
gint g_vsprintf  (gchar       *string,
                  const gchar *format,
                  va_list      args);
gint g_vasprintf (gchar      **string,
                  const gchar *format,
                  va_list      args);

#ifdef __cplusplus
}
#endif

#endif /* __G_PRINTF_H__ */
