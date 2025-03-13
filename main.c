/*
** ============================================================================
** Name        : mnggui.c
** Author      : Ajim Tamboli, Jemish Kaklotar
** Version     :
** Copyright   : K. Mueller, 20-SEP-2022
** Description : Measurement Network Measurement Gateway GUI Template
** ============================================================================
*/


#include "main.h"


uint32_t main(uint32_t argc, char *argv[])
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
  
  pthread_mutex_init(&ui_mutex,NULL);

  GThread *thread = g_thread_new("periodicThread", (GThreadFunc) PeriodicThread, (gpointer)&Server_Connected);
  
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
