#ifndef GUI_H
#define GUI_H

GtkWidget *view;
GtkTextBuffer *st_buf, *label_buffer1, *label_buffer2;
GtkWidget *status_line;

GtkWidget *window;
GtkWidget *vbox, *vbox1, *vbox2;
GtkWidget *hbox;

GtkWidget *label1, *label2;

// file menu
GtkWidget *menubar;
GtkWidget *fileMenu;
GtkWidget *fileMi;
GtkWidget *quitMi;

SlopeFigure *figure;

GtkWidget *textentry;

void Main_Window();
void File_Menu();
void Status_Line();
void Slope_Graph();
void Scroll_window();
void User_Input();

#endif