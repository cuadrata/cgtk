/* GTK - The GIMP Toolkit
 * Keys in GtkEntry, typed with key events as the user would. Needs a
 * display: without one it is skipped.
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
#include <gtk/gtk.h>
#include <gdk/gdkkeysyms.h>

static gint failures = 0;

static void
check (gboolean ok, const gchar *what)
{
  if (!ok)
    {
      printf ("FAIL: %s\n", what);
      failures++;
    }
}

static gboolean
key (GtkWidget *widget, guint keyval, guint state)
{
  GdkEventKey event;
  gchar string[2] = { 0, 0 };

  memset (&event, 0, sizeof event);
  event.type = GDK_KEY_PRESS;
  event.window = widget->window;
  event.send_event = TRUE;
  event.time = GDK_CURRENT_TIME;
  event.state = state;
  event.keyval = keyval;
  if (keyval >= 0x20 && keyval < 0x7f && !(state & GDK_CONTROL_MASK))
    string[0] = keyval;
  event.string = string;
  event.length = strlen (string);
  return gtk_widget_event (widget, (GdkEvent *) &event);
}

static gboolean
selected (GtkWidget *widget, gint start, gint end)
{
  GtkEditable *editable = GTK_EDITABLE (widget);

  return MIN (editable->selection_start_pos, editable->selection_end_pos) == start &&
         MAX (editable->selection_start_pos, editable->selection_end_pos) == end;
}

static void
test_select_all (GtkWidget *box)
{
  GtkWidget *entry = gtk_entry_new ();
  GtkEditable *editable = GTK_EDITABLE (entry);
  gchar *text;

  gtk_box_pack_start (GTK_BOX (box), entry, FALSE, FALSE, 0);
  gtk_widget_show (entry);
  gtk_widget_grab_focus (entry);

  /* With nothing in it, Ctrl+A is still the entry's and selects nothing */
  check (key (entry, GDK_a, GDK_CONTROL_MASK), "empty: Ctrl+A taken");
  check (selected (entry, 0, 0), "empty: nothing selected");

  gtk_entry_set_text (GTK_ENTRY (entry), "hello world");
  gtk_editable_set_position (editable, 3);
  check (key (entry, GDK_a, GDK_CONTROL_MASK), "Ctrl+A taken");
  check (selected (entry, 0, 11), "Ctrl+A selects all");

  /* What is typed then replaces it */
  key (entry, GDK_x, 0);
  text = gtk_editable_get_chars (editable, 0, -1);
  check (strcmp (text, "x") == 0, "typing replaces what Ctrl+A selected");
  g_free (text);

  /* With Caps Lock the keyval is the capital */
  gtk_entry_set_text (GTK_ENTRY (entry), "caps");
  check (key (entry, GDK_A, GDK_CONTROL_MASK | GDK_LOCK_MASK), "Ctrl+A with Caps Lock taken");
  check (selected (entry, 0, 4), "Ctrl+A with Caps Lock selects all");

  /* Home is the way to the start of the line now */
  gtk_entry_set_text (GTK_ENTRY (entry), "home");
  gtk_editable_select_region (editable, 0, 0);
  gtk_editable_set_position (editable, 4);
  key (entry, GDK_Home, 0);
  check (gtk_editable_get_position (editable) == 0, "Home goes to the start");

  /* Ctrl+Shift+A and Ctrl+Alt+A are not select all, and not taken */
  check (!key (entry, GDK_A, GDK_CONTROL_MASK | GDK_SHIFT_MASK), "Ctrl+Shift+A not taken");
  check (!key (entry, GDK_a, GDK_CONTROL_MASK | GDK_MOD1_MASK), "Ctrl+Alt+A not taken");
  check (selected (entry, 0, 0), "nothing selected by them");

  /* Text that cannot be edited can still be selected for copying */
  gtk_entry_set_text (GTK_ENTRY (entry), "read only");
  gtk_editable_set_editable (editable, FALSE);
  check (key (entry, GDK_a, GDK_CONTROL_MASK), "read only: Ctrl+A taken");
  check (selected (entry, 0, 9), "read only: Ctrl+A selects all");
  gtk_editable_set_editable (editable, TRUE);
}

int
main (int argc, char **argv)
{
  GtkWidget *window, *box;

  if (!gtk_init_check (&argc, &argv))
    {
      printf ("SKIP: no display\n");
      return 77;
    }

  window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
  box = gtk_vbox_new (FALSE, 0);
  gtk_container_add (GTK_CONTAINER (window), box);
  gtk_widget_show (box);
  gtk_widget_show (window);

  test_select_all (box);

  gtk_widget_destroy (window);
  if (failures)
    printf ("%d failed\n", failures);
  return failures ? 1 : 0;
}
