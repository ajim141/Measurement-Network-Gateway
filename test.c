#include <gtk/gtk.h>
#include <glib.h>

// Function to update the label in the main thread
gboolean update_label(gpointer data) {
    GtkLabel *label = GTK_LABEL(data);
    gtk_label_set_text(label, "Computation Completed!");
    return G_SOURCE_REMOVE; // Remove the idle source after it runs
}

// Background thread function
void *background_task(gpointer data) {
    GtkLabel *label = GTK_LABEL(data);

    // Simulate a long computation
    g_usleep(5000000); // Sleep for 5 seconds

    // Schedule the label update in the main thread
    gdk_threads_add_idle(update_label, label);

    return NULL;
}

uint32_t main(uint32_t argc, char *argv[]) {
    GtkWidget *window;
    GtkWidget *label;
    GtkWidget *button;
    GtkWidget *vbox;

    gtk_init(&argc, &argv);

    // Create a simple GTK window
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "gdk_threads_add_idle Example");
    gtk_container_set_border_width(GTK_CONTAINER(window), 20);

    // Create a vertical box layout
    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    // Create a label
    label = gtk_label_new("Click the button to start computation.");
    gtk_box_pack_start(GTK_BOX(vbox), label, TRUE, TRUE, 0);

    // Create a button
    button = gtk_button_new_with_label("Start Computation");
    gtk_box_pack_start(GTK_BOX(vbox), button, TRUE, TRUE, 0);

    // Button click handler
    g_signal_connect(button, "clicked", G_CALLBACK(background_task), label);

    // Window close handler
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Show all widgets
    gtk_widget_show_all(window);

    gtk_main();
    return 0;
}
