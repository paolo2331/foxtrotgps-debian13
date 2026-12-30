

#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

#include <gtk/gtk.h>

#include "support.h"

#define UI_BUILDER_DATA_KEY "foxtrotgps-ui-builder"

GtkBuilder *
ui_builder_new (const gchar *filename,
                const gchar *root_object,
                const gchar *translation_domain)
{
  GtkBuilder *builder = gtk_builder_new ();
  GError *error = NULL;
  gint loaded;

  gtk_builder_set_translation_domain (builder, translation_domain);

  if (root_object)
    {
      gchar *objects[] = { (gchar *) root_object, NULL };
      loaded = gtk_builder_add_objects_from_file (builder, filename,
                                                  objects, &error);
    }
  else
    loaded = gtk_builder_add_from_file (builder, filename, &error);

  if (loaded == 0)
    {
      g_warning ("Could not load UI file %s: %s", filename,
                 error ? error->message : "unknown GtkBuilder error");
      if (error)
        g_error_free (error);
      g_object_unref (builder);
      return NULL;
    }

  {
    GSList *objects = gtk_builder_get_objects (builder);
    GSList *item;

    for (item = objects; item; item = item->next)
      g_object_set_data (G_OBJECT (item->data), UI_BUILDER_DATA_KEY, builder);
    g_slist_free (objects);
  }

  return builder;
}

void
ui_builder_connect_signals (GtkBuilder *builder)
{
  gtk_builder_connect_signals (builder, NULL);
}

GtkWidget *
ui_builder_get_widget (GtkBuilder *builder,
                       const gchar *widget_name)
{
  GObject *object = gtk_builder_get_object (builder, widget_name);

  if (GTK_IS_WIDGET (object))
    return GTK_WIDGET (object);

  if (GTK_IS_ACTION (object))
    {
      GSList *proxies = gtk_action_get_proxies (GTK_ACTION (object));
      GtkWidget *widget = proxies ? GTK_WIDGET (proxies->data) : NULL;
      g_slist_free (proxies);
      if (widget)
        return widget;
    }

  g_warning ("Widget not found: %s", widget_name);
  return NULL;
}

GtkWidget*
lookup_widget                          (GtkWidget       *widget,
                                        const gchar     *widget_name)
{
  GtkWidget *parent, *found_widget;
  GtkBuilder *builder;

  for (;;)
    {
      builder = g_object_get_data (G_OBJECT (widget), UI_BUILDER_DATA_KEY);
      if (builder)
        {
          found_widget = ui_builder_get_widget (builder, widget_name);
          if (found_widget)
            return found_widget;
        }

      if (GTK_IS_MENU (widget))
        parent = gtk_menu_get_attach_widget (GTK_MENU (widget));
      else
        parent = widget->parent;
      if (!parent)
        parent = (GtkWidget*) g_object_get_data (G_OBJECT (widget), "GladeParentKey");
      if (parent == NULL)
        break;
      widget = parent;
    }

  found_widget = (GtkWidget*) g_object_get_data (G_OBJECT (widget),
                                                 widget_name);
  if (!found_widget)
    g_warning ("Widget not found: %s", widget_name);
  return found_widget;
}

static GList *pixmaps_directories = NULL;


void
add_pixmap_directory                   (const gchar     *directory)
{
  pixmaps_directories = g_list_prepend (pixmaps_directories,
                                        g_strdup (directory));
}


static gchar*
find_pixmap_file                       (const gchar     *filename)
{
  GList *elem;


  elem = pixmaps_directories;
  while (elem)
    {
      gchar *pathname = g_strdup_printf ("%s%s%s", (gchar*)elem->data,
                                         G_DIR_SEPARATOR_S, filename);
      if (g_file_test (pathname, G_FILE_TEST_EXISTS))
        return pathname;
      g_free (pathname);
      elem = elem->next;
    }
  return NULL;
}


GtkWidget*
create_pixmap                          (GtkWidget       *widget,
                                        const gchar     *filename)
{
  gchar *pathname = NULL;
  GtkWidget *pixmap;

  if (!filename || !filename[0])
      return gtk_image_new ();

  pathname = find_pixmap_file (filename);

  if (!pathname)
    {
      g_warning (_("Couldn't find pixmap file: %s"), filename);
      return gtk_image_new ();
    }

  pixmap = gtk_image_new_from_file (pathname);
  g_free (pathname);
  return pixmap;
}


GdkPixbuf*
create_pixbuf                          (const gchar     *filename)
{
  gchar *pathname = NULL;
  GdkPixbuf *pixbuf;
  GError *error = NULL;

  if (!filename || !filename[0])
      return NULL;

  pathname = find_pixmap_file (filename);

  if (!pathname)
    {
      g_warning (_("Couldn't find pixmap file: %s"), filename);
      return NULL;
    }

  pixbuf = gdk_pixbuf_new_from_file (pathname, &error);
  if (!pixbuf)
    {
      fprintf (stderr, _("Failed to load pixbuf file: %s: %s\n"),
               pathname, error->message);
      g_error_free (error);
    }
  g_free (pathname);
  return pixbuf;
}


void
atk_action_set_description_by_name       (AtkAction       *action,
                                        const gchar     *action_name,
                                        const gchar     *description)
{
  gint n_actions, i;

  n_actions = atk_action_get_n_actions (action);
  for (i = 0; i < n_actions; i++)
    {
      if (!strcmp (atk_action_get_name (action, i), action_name))
        atk_action_set_description (action, i, description);
    }
}

