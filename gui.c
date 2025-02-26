#include "main.h"

void Main_Window()
{
    // main window
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    gtk_window_set_default_size(GTK_WINDOW(window), 1000, 800);
    gtk_window_set_title(GTK_WINDOW(window), "MNG Control");
    gtk_container_set_border_width(GTK_CONTAINER(window), 5);
    // main window code ends here

    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), vbox);
}

void File_Menu()
{
    // file menu
    menubar = gtk_menu_bar_new();
    fileMenu = gtk_menu_new();

    fileMi = gtk_menu_item_new_with_label("File");
    quitMi = gtk_menu_item_new_with_label("Quit");

    gtk_menu_item_set_submenu(GTK_MENU_ITEM(fileMi), fileMenu);
    gtk_menu_shell_append(GTK_MENU_SHELL(fileMenu), quitMi);
    gtk_menu_shell_append(GTK_MENU_SHELL(menubar), fileMi);
    gtk_box_pack_start(GTK_BOX(vbox), menubar, FALSE, TRUE, 0);
    g_signal_connect(G_OBJECT(window), "destroy",
                     G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(G_OBJECT(quitMi), "activate",
                     G_CALLBACK(gtk_main_quit), NULL);
    // file menu code ends here
}

void Status_Line()
{
    // status line
    status_line = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(status_line), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(status_line), TRUE);
    st_buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(status_line));
    gtk_text_buffer_set_text(st_buf, "Status", -1);
    gtk_text_view_set_left_margin(GTK_TEXT_VIEW(status_line), 10);
    gtk_box_pack_start(GTK_BOX(vbox), status_line, FALSE, TRUE, 0);
    // status line end here
}

void Slope_Graph()
{
    view = slope_view_new();
    figure = slope_figure_new();
    slope_view_set_figure(SLOPE_VIEW(view), figure);

    gtk_box_pack_start(GTK_BOX(vbox), view, FALSE, FALSE, 0);

    // plot the graph
    Plot_Init();

    scale1 = slope_xyscale_new_axis("time in seconds", "measurements", "realtime");

    slope_figure_add_scale(SLOPE_FIGURE(figure), scale1);

    adcSeries = slope_xyseries_new_filled("ADC", timeADCData, valADCData, N_DATA, "b-");
    slope_scale_add_item(scale1, adcSeries);
    tmpsSeries = slope_xyseries_new_filled("TMPS", timeTMPSData, valTMPSData, N_DATA, "r-");
    slope_scale_add_item(scale1, tmpsSeries);
}

void Scroll_window()
{
    // Create horizontal box to hold two vertical containers (each with a label and scroll window)
    hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);

    // First Vertical Box for First Scroll Window
    vbox1 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    label1 = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(label1), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(label1), TRUE);
    gtk_widget_set_size_request(label1, -1, 30); // Fixed height for label

    label_buffer1 = gtk_text_view_get_buffer(GTK_TEXT_VIEW(label1));
    // gtk_text_buffer_set_text(label_buffer1, "Status Message", -1); // Set title text
    gtk_text_buffer_create_tag(label_buffer1, "blue_bold", "foreground", "blue", "weight", PANGO_WEIGHT_BOLD, NULL);

    GtkTextIter iter_label1;
    gtk_text_buffer_get_iter_at_offset(label_buffer1, &iter_label1, 0);
    gtk_text_buffer_insert_with_tags_by_name(label_buffer1, &iter_label1, "Title 1", -1, "blue_bold", NULL);

    scrolledwindow1 = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolledwindow1), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);

    textview1 = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(textview1), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(textview1), TRUE);
    gtk_container_add(GTK_CONTAINER(scrolledwindow1), textview1);

    buffer1 = gtk_text_view_get_buffer(GTK_TEXT_VIEW(textview1));
    gtk_text_buffer_create_tag(buffer1, "blue_fg", "foreground", "blue", NULL);
    gtk_text_buffer_create_tag(buffer1, "bold", "weight", PANGO_WEIGHT_BOLD, NULL);
    gtk_text_buffer_get_iter_at_offset(buffer1, &iter1, 0);
    // gtk_text_buffer_insert_with_tags_by_name(buffer1, &iter1, "Status Messages:\n", -1, "blue_fg", "bold", NULL);
    vadj1 = gtk_scrolled_window_get_vadjustment(GTK_SCROLLED_WINDOW(scrolledwindow1));

    gtk_box_pack_start(GTK_BOX(vbox1), label1, FALSE, FALSE, 2);
    gtk_box_pack_start(GTK_BOX(vbox1), scrolledwindow1, TRUE, TRUE, 5);

    // Second Vertical Box for Second Scroll Window
    vbox2 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    label2 = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(label2), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(label2), TRUE);
    gtk_widget_set_size_request(label2, -1, 30); // Fixed height for label

    label_buffer2 = gtk_text_view_get_buffer(GTK_TEXT_VIEW(label2));
    gtk_text_buffer_create_tag(label_buffer2, "blue_bold", "foreground", "blue", "weight", PANGO_WEIGHT_BOLD, NULL);

    GtkTextIter iter_label2;
    gtk_text_buffer_get_iter_at_offset(label_buffer2, &iter_label2, 0);
    gtk_text_buffer_insert_with_tags_by_name(label_buffer2, &iter_label2, "Title 2", -1, "blue_bold", NULL);

    scrolledwindow2 = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolledwindow2), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);

    textview2 = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(textview2), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(textview2), TRUE);
    gtk_container_add(GTK_CONTAINER(scrolledwindow2), textview2);

    buffer2 = gtk_text_view_get_buffer(GTK_TEXT_VIEW(textview2));
    gtk_text_buffer_create_tag(buffer2, "blue_fg", "foreground", "blue", NULL);
    gtk_text_buffer_create_tag(buffer2, "bold", "weight", PANGO_WEIGHT_BOLD, NULL);
    gtk_text_buffer_get_iter_at_offset(buffer2, &iter2, 0);
    // gtk_text_buffer_insert_with_tags_by_name(buffer2, &iter2, "Status Messages:\n", -1, "blue_fg", "bold", NULL);
    vadj2 = gtk_scrolled_window_get_vadjustment(GTK_SCROLLED_WINDOW(scrolledwindow2));

    gtk_box_pack_start(GTK_BOX(vbox2), label2, FALSE, FALSE, 2);
    gtk_box_pack_start(GTK_BOX(vbox2), scrolledwindow2, TRUE, TRUE, 5);

    // Pack both vertical boxes into the horizontal box
    gtk_box_pack_start(GTK_BOX(hbox), vbox1, TRUE, TRUE, 5);
    gtk_box_pack_start(GTK_BOX(hbox), vbox2, TRUE, TRUE, 5);

    // Ensure vbox is initialized and pack hbox inside
    if (!vbox)
    {
        vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    }
    gtk_box_pack_start(GTK_BOX(vbox), hbox, TRUE, TRUE, 5);
}

void User_Input()
{
    textentry = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(textentry), CMD_LEN);
    g_signal_connect(G_OBJECT(textentry), "activate", G_CALLBACK(cmd_callback), (gpointer)textentry);

    gtk_box_pack_start(GTK_BOX(vbox), textentry, FALSE, TRUE, 0);
}