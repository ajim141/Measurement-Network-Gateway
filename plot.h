//

#ifndef PLOT_H_
#define PLOT_H_

#define TOTAL_SENSORS 3
#define ACTIVE 1
#define DEACTIVE 0

#define CMD_LEN 64

#define N_DATA 500
double timeADCData[N_DATA];
double timeTMPSData[N_DATA];
double valADCData[N_DATA];
double valTMPSData[N_DATA];

#define STR_MAX 32
#define CMD_LEN 64
char Cmd_String[CMD_LEN];
char Server_Name[STR_MAX];
char settext1[STR_MAX];
char settext2[STR_MAX];

GtkTextBuffer *st_buf;
volatile int Do_Data_Transfer;
int Per_Thr_Count;

SlopeItem *adcSeries, *tmpsSeries;
SlopeScale *scale1;

GtkWidget *textview1, *textview2, *scrolledwindow1, *scrolledwindow2;

GtkWidget *view;

GtkTextBuffer *buffer1, *buffer2;
GtkTextIter iter1, iter2, iter_label1, iter_label2;

GtkAdjustment *vadj1, *vadj2;

Srv_Send_struct Meas_Data;
Clnt_Send_struct Clnt_Data;

static int sensor_status[TOTAL_SENSORS];

extern int clear_screen;

// #define ADC 1 // blue color
// #define RTC 2 // red color
// #define ALL 3
// #define RLED 4
// #define WLED 5

// updated as per harsh's server
#define NOSENSOR 0
// #define ADC0_SENSOR_ID 0  // not implemented // implement is later
// #define ADC1_SENSOR_ID 123
// #define TMPS_SENSOR_ID 2
// #define ADC01TMPS_ID 0X01
#define LED_READ_ID 4
#define LED_WRITE_ID 5

#define ADC0_SENSOR_ID 0
#define ADC1_SENSOR_ID 1
#define TMPS_SENSOR_ID 2

// first level command
#define CMD_SEND 0X01
#define CMD_DISABLE 0X02
#define CMD_ENABLE 0X03
#define CMD_FRQ_CHANGE 0X04
#define CMD_TEST 0X05
#define CMD_DISCONN 0X06
#define CMD_SHUTDOWN 0X07
#define CMD_LED 0X08

// definations of harsh ends here

// text style
#define LOG_TEXT 0
#define BOLD_BLACK 1
#define NORMAL_BLUE 2
#define BOLD_BLUE 3
#define TITLE -1

// data transfer
#define DATA_UNAVAILABLE 0
#define DATA_AVAILABLE 1

// msg types
#define MSGTYP_DATA 0X11
#define MSGTYP_ACK 0X12
#define MSGTYP_ERR 0X13

// defined by AJIM
static int sensor = NOSENSOR; // all sensors are disabled

void Plot_Init();

void Plot_Update(double_t y0_new, double_t y1_new, double_t timeADC, double_t timeTMPS);

void PrintText(char *msg, int textStyle, int sensorType);

gboolean PeriodicThread(int *is_connected);

void cmd_callback(GtkWidget *widget, GtkWidget *entry);

void AutoScroll();

void NO_DATA_ANIMATION();

void Connect_to_Server(char *Cmd_String);

void SetInfoMessage(char *warningMessage);

void graph_selection(int sensor_status[], double timeADC, double timeTMPS);

#endif // PLOT_H_