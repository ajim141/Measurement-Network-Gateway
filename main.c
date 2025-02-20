/*
** ============================================================================
** Name        : mnggui.c
** Author      : Kai Mueller
** Version     :
** Copyright   : K. Mueller, 20-SEP-2022
** Description : Measurement Network Measurement Gateway GUI Template
** ============================================================================
*/


#include "main.h"


int main(int argc, char *argv[])
{
 
  gtk_init(&argc, &argv);

  Main_Window();

  File_Menu();

  Status_Line();

  Slope_Graph();

  Scroll_window();
  
  User_Input();

  // tcp code starts here
  Server_Connected = 0;
  Do_Data_Transfer = 0;
  
  pthread_mutex_init(&ui_mutex,NULL);

  // g_timeout_add(500, (GSourceFunc)PeriodicThread, (gpointer)&Server_Connected);
  GThread *thread = g_thread_new("thread", (GThreadFunc) PeriodicThread, (gpointer)&Server_Connected);
  
  // // tcp code ends here
  if(thread == NULL){
    printf("thread creation failed\n");
  }else{
    printf("thread is created successfully \n");
  }

  // printf("thread is craeted %d %s\n", period, g_thread_get_name(period));

  gtk_widget_show_all(window);
  gtk_main();

  

  g_thread_join(thread);
  ClientDisconnect();

  printf("Client disconnected.\n");
  return 0;
}
