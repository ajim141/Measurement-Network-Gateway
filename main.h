#ifndef MAIN_H
#define MAIN_H

#include <gtk/gtk.h>
#include <math.h>
#include <string.h>
#include <slope/slope.h>
#include <signal.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>  // for open
#include <unistd.h> // for close
#include <pthread.h>
#include <time.h>
#include "tcpmessage.h"
#include "gui.h"
#include "plot.h"
#include "handler.h"

pthread_mutex_t ui_mutex;

extern uint32_t start_stop;

struct timespec req, rem;


#endif