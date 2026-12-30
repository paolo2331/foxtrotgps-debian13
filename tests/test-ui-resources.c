#include <gtk/gtk.h>
#include <string.h>

#define UI_FILE "../data/foxtrotgps.ui"

static const char *root_ids[] = {
	"window1",
	"window5",
	"window6",
	"window8",
	"window10",
	"window12",
	"dialog7",
	"dialog9",
	"win13_biggeo",
	NULL
};

static GtkBuilder *
load_root(const char *root_id)
{
	GtkBuilder *builder = gtk_builder_new();
	gchar *objects[] = { (gchar *) root_id, NULL };
	GError *error = NULL;

	if (gtk_builder_add_objects_from_file(builder, UI_FILE, objects,
	                                      &error) == 0) {
		g_printerr("Could not load UI root %s: %s\n", root_id,
		           error ? error->message : "unknown GtkBuilder error");
		if (error)
			g_error_free(error);
		g_object_unref(builder);
		return NULL;
	}

	return builder;
}

static void
drain_events(void)
{
	while (gtk_events_pending())
		gtk_main_iteration();
}

int
main(int argc, char **argv)
{
	unsigned int i;

	if (!gtk_init_check(&argc, &argv)) {
		g_printerr("GTK could not connect to a display\n");
		return 1;
	}

	if (argc == 3 && strcmp(argv[1], "--track-list") == 0) {
		GtkBuilder *builder;
		GtkWidget *window;
		GtkWidget *list_box;
		GtkWidget *row;
		GtkWidget *label;
		char *filename;

		if (!g_file_test(argv[2], G_FILE_TEST_IS_REGULAR)) {
			g_printerr("Track fixture does not exist: %s\n", argv[2]);
			return 1;
		}
		filename = g_path_get_basename(argv[2]);
		builder = load_root("window12");
		if (builder == NULL) {
			g_free(filename);
			return 1;
		}

		window = GTK_WIDGET(gtk_builder_get_object(builder, "window12"));
		list_box = GTK_WIDGET(gtk_builder_get_object(builder, "vbox39"));
		if (window == NULL || list_box == NULL) {
			g_printerr("Track list UI is incomplete\n");
			g_free(filename);
			g_object_unref(builder);
			return 1;
		}

		row = gtk_event_box_new();
		label = gtk_label_new(filename);
		g_free(filename);
		gtk_misc_set_alignment(GTK_MISC(label), 0, 0);
		gtk_misc_set_padding(GTK_MISC(label), 3, 2);
		gtk_container_add(GTK_CONTAINER(row), label);
		gtk_box_pack_start(GTK_BOX(list_box), row, FALSE, FALSE, 0);
		gtk_widget_show_all(window);
		gtk_main();
		gtk_widget_destroy(window);
		g_object_unref(builder);
		return 0;
	}

	for (i = 0; root_ids[i] != NULL; i++) {
		const char *root_id = root_ids[i];
		GtkBuilder *builder = load_root(root_id);
		GtkWidget *window;

		if (builder == NULL)
			return 1;

		window = GTK_WIDGET(gtk_builder_get_object(builder, root_id));
		if (window == NULL || !GTK_IS_WINDOW(window)) {
			g_printerr("UI root is missing or is not a window: %s\n",
			           root_id);
			g_object_unref(builder);
			return 1;
		}

		gtk_widget_show_all(window);
		drain_events();

		if (!GTK_WIDGET_VISIBLE(window)) {
			g_printerr("UI root did not become visible: %s\n", root_id);
			gtk_widget_destroy(window);
			g_object_unref(builder);
			return 1;
		}

		gtk_widget_destroy(window);
		drain_events();
		g_object_unref(builder);
		g_print("Loaded and closed %s\n", root_id);
	}

	return 0;
}
