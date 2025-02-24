#include "main.h"

static int printDataIndexADC = 1;
static int printDataIndexTMPS = 1;
static int iteration = 1;
volatile static int command;
int start_stop = 0;
int clear_screen = 0;
char *str = NULL;
static int iterator = 0;

void Plot_Init()
{

    memset(X1_Data, 0.0, N_DATA * sizeof(double_t));
    memset(X2_Data, 0.0, N_DATA * sizeof(double_t));
    memset(Y1_Data, 0.0, N_DATA * sizeof(double_t));
    memset(Y2_Data, 0.0, N_DATA * sizeof(double_t));
    series1 = slope_xyseries_new_filled("ADC", X1_Data, Y1_Data, N_DATA, "b-");
    series2 = slope_xyseries_new_filled("RTC", X2_Data, Y2_Data, N_DATA, "r-");
    slope_view_redraw(SLOPE_VIEW(view));
}

void Plot_Nothing()
{
}

void Plot_ADC()
{
    slope_xyseries_update_data((SlopeXySeries *)series1, X1_Data, Y1_Data, iterator);

    slope_view_redraw(SLOPE_VIEW(view));
}

void Plot_TMPS()
{
    slope_xyseries_update_data((SlopeXySeries *)series2, X1_Data, Y2_Data, iterator);

    slope_view_redraw(SLOPE_VIEW(view));
}

void Plot_ADC_TMPS()
{

    // int i;
    // for (i = 0; i < iterator; i++)
    // {
    //     printf("%.3f %.3f %.3f %.3f\n", X1_Data[i], Y1_Data[i], X2_Data[i], Y2_Data[i]);
    // }

    slope_xyseries_set_data((SlopeXySeries *)series1, X1_Data, Y1_Data, iterator);

    slope_xyseries_set_data((SlopeXySeries *)series2, X2_Data, Y2_Data, iterator);
    if (iterator >= N_DATA - 1)
    {
        slope_xyscale_set_x_range((SlopeXyScale *)scale1, X1_Data[N_DATA - 1] - 1.5, X1_Data[N_DATA - 1] + 0.5);
    }
    else
    {
        slope_xyscale_set_x_range((SlopeXyScale *)scale1, 0, 3);
    }
    slope_xyscale_set_y_range((SlopeXyScale *)scale1, 0, 40);

    slope_view_redraw(SLOPE_VIEW(view));
}

void AutoScroll()
{
    // GtkAdjustment *vadj = gtk_scrolled_window_get_vadjustment(GTK_SCROLLED_WINDOW(scrolledwindow));
    // int current_value = gtk_adjustment_get_value(vadj);
    // int upper_value = gtk_adjustment_get_upper(vadj) - gtk_adjustment_get_page_size(vadj); // Scroll to the bottom
    // gtk_adjustment_set_value(vadj, upper_value);                                           // Scroll to the bottom

    gdouble upper_value = gtk_adjustment_get_upper(vadj2) - gtk_adjustment_get_page_size(vadj2);
    if (upper_value > 0)
    {
        gtk_adjustment_set_value(vadj2, upper_value);
    }
    upper_value = gtk_adjustment_get_upper(vadj1) - gtk_adjustment_get_page_size(vadj1);
    if (upper_value > 0)
    {
        gtk_adjustment_set_value(vadj1, upper_value);
    }
}

void Print_Received_Data(Srv_Send_struct *Meas_Data)
{
    int i;
    for (i = 0; i < Meas_Data->nsamples; i++)
    {
        printf("msg: %d samples:%d scnt: %d sid: %d time: %1.3f value:%1.2f \n",
               Meas_Data->msg_type, Meas_Data->nsamples, Meas_Data->scount, Meas_Data->sid[i], (Meas_Data->stime[i]) / 1000.0, Meas_Data->sval[i] / 100.0);
    }
}

void SetInfoMessage(char *warningMessage)
{
    gtk_text_buffer_set_text(st_buf, warningMessage, -1);
}

void Connect_to_Server(char *Cmd_String)
{
}

void Plot_Update(double_t y0_new, double_t y1_new, double_t timeADC, double_t timeTMPS)
{
    int k;
    if (iterator >= N_DATA - 1)
    {
        for (k = 0; k < N_DATA - 1; k++)
        {
            Y1_Data[k] = Y1_Data[k + 1];
            Y1_Data[N_DATA - 1] = y0_new;

            Y2_Data[k] = Y2_Data[k + 1];
            Y2_Data[N_DATA - 1] = y1_new;

            X1_Data[k] = X1_Data[k + 1];
            X1_Data[N_DATA - 1] = timeADC;

            X2_Data[k] = X2_Data[k + 1];
            X2_Data[N_DATA - 1] = timeTMPS;

            iterator = N_DATA;
        }
        // printf("ndata\n");
    }
    else if (iterator < N_DATA - 1)
    {
        Y1_Data[iterator] = y0_new;
        Y2_Data[iterator] = y1_new;

        X1_Data[iterator] = timeADC;
        X2_Data[iterator] = timeTMPS;
        iterator++;
        // printf("kval %d\n", iterator);
    }
}
void graph_selection(int sensor_status[])
{

    if (sensor_status[ADC1_SENSOR_ID] == ACTIVE)
        slope_xyseries_set_data((SlopeXySeries *)series1, X1_Data, Y1_Data, iterator);
    if (sensor_status[TMPS_SENSOR_ID] == ACTIVE)
        slope_xyseries_set_data((SlopeXySeries *)series2, X2_Data, Y2_Data, iterator);
    
    if (iterator >= N_DATA - 1)
    {
        slope_xyscale_set_x_range((SlopeXyScale *)scale1, X1_Data[N_DATA - 1] - 1.5, X1_Data[N_DATA - 1] + 0.5);
    }
    else
    {
        slope_xyscale_set_x_range((SlopeXyScale *)scale1, 0, 3);
    }
    slope_xyscale_set_y_range((SlopeXyScale *)scale1, 0, 40);
    if (sensor_status[ADC0_SENSOR_ID] == ACTIVE || sensor_status[ADC1_SENSOR_ID] == ACTIVE || sensor_status[TMPS_SENSOR_ID] == ACTIVE)
    {
        slope_view_redraw(SLOPE_VIEW(view));
    }
}

void PrintText(char *msg, int textStyle, int sensorType)
{
    GtkTextIter istart, iend;
    switch (textStyle)
    {
    case LOG_TEXT:
        // printf("test text\n");
        // printf("text buffer is initiliazed\n");
        if (sensorType == ADC)
        {
            if (GTK_IS_TEXT_VIEW(textview1) && gtk_widget_get_realized(GTK_WIDGET(textview1)))
            {
                if (gtk_widget_get_visible(GTK_WIDGET(textview1)) == TRUE)
                {
                    if (buffer1 != NULL)
                    {
                        gtk_text_buffer_get_end_iter(buffer1, &iter1);
                        gtk_text_buffer_insert(buffer1, &iter1, msg, -1);
                    }
                }
            }
        }
        else if (sensorType == TMPS)
        {
            if (GTK_IS_TEXT_VIEW(textview2) && gtk_widget_get_realized(GTK_WIDGET(textview2)))
            {
                if (gtk_widget_get_visible(GTK_WIDGET(textview2)) == TRUE)
                {
                    if (buffer2 != NULL)
                    {

                        gtk_text_buffer_get_end_iter(buffer2, &iter2);
                        gtk_text_buffer_insert(buffer2, &iter2, msg, -1);
                    }
                }
            }
        }
        break;

    case BOLD_BLACK:
        if (GTK_IS_TEXT_VIEW(textview1))
        {
            if (gtk_widget_get_visible(GTK_WIDGET(textview1)) == TRUE)
            {
                if (buffer1 != NULL)
                {
                    gtk_text_buffer_insert_with_tags_by_name(buffer1, &iter1, msg, -1, "bold", NULL);
                }
            }
        }
        break;

    case NORMAL_BLUE:
        if (GTK_IS_TEXT_VIEW(textview1))
        {
            if (gtk_widget_get_visible(GTK_WIDGET(textview1)) == TRUE)
            {
                if (buffer1 != NULL)
                {
                    gtk_text_buffer_insert_with_tags_by_name(buffer1, &iter1, msg, -1, "blue_fg", NULL);
                }
            }
        }
        break;

    case BOLD_BLUE:
        if (GTK_IS_TEXT_VIEW(textview1))
        {
            if (gtk_widget_get_visible(GTK_WIDGET(textview1)) == TRUE)
            {
                if (buffer1 != NULL)
                {
                    gtk_text_buffer_insert_with_tags_by_name(buffer1, &iter1, msg, -1, "blue_fg", "bold", NULL);
                }
            }
        }
        break;

    default:
        if (sensorType == ADC)
        {
            if (label_buffer1 != NULL)
            {
                gtk_text_buffer_get_start_iter(label_buffer1, &istart);
                gtk_text_buffer_get_iter_at_line(label_buffer1, &iend, 1);
                gtk_text_buffer_delete(label_buffer1, &istart, &iend);
                gtk_text_buffer_get_start_iter(label_buffer1, &iter_label1);
                gtk_text_buffer_create_tag(label_buffer1, "blue_fg", "foreground", "blue", NULL);
                gtk_text_buffer_create_tag(label_buffer1, "bold", "weight", PANGO_WEIGHT_BOLD, NULL);
                gtk_text_buffer_insert_with_tags_by_name(label_buffer1, &iter_label1, msg, -1, "blue_fg", "bold", NULL);
            }
        }
        if (sensorType == TMPS)
        {
            if (label_buffer2 != NULL)
            {
                gtk_text_buffer_get_start_iter(label_buffer2, &istart);
                gtk_text_buffer_get_iter_at_line(label_buffer2, &iend, 1);
                gtk_text_buffer_delete(label_buffer2, &istart, &iend);
                gtk_text_buffer_get_start_iter(label_buffer2, &iter_label2);
                gtk_text_buffer_create_tag(label_buffer2, "blue_fg", "foreground", "blue", NULL);
                gtk_text_buffer_create_tag(label_buffer2, "bold", "weight", PANGO_WEIGHT_BOLD, NULL);
                gtk_text_buffer_insert_with_tags_by_name(label_buffer2, &iter_label2, msg, -1, "blue_fg", "bold", NULL);
            }
        }
    }
}

gboolean PeriodicThread(int *is_connected)
{
    int n_read = 0;
    int k = 0;
    double_t y0_new = 0;
    double_t y1_new = 0;
    int cnt = 0;

    // initialize the client data
    Clnt_Data.cmd = CMD_SEND;
    Clnt_Data.param[ADC] = ACTIVE;
    Clnt_Data.param[TMPS] = ACTIVE;

    sensor_status[ADC0_SENSOR_ID] = ACTIVE;
    sensor_status[ADC1_SENSOR_ID] = ACTIVE;
    sensor_status[TMPS_SENSOR_ID] = ACTIVE;

    while (TRUE)
    {
        while (Server_Connected != 0 && start_stop == 1)
        {

            // printf("%d test text before\n", Clnt_Data.cmd);
            pthread_mutex_lock(&ui_mutex);
            // write logic
            cnt = write(clientSocket, &Clnt_Data, sizeof(Clnt_Send_struct));

            // printf("%d test text after\n", Clnt_Data.cmd);
            if (cnt < 0)
            {
                printf("write failed %d\n", cnt);
                break;
            }

            bzero(&Meas_Data, sizeof(Srv_Send_struct));
            cnt = read(clientSocket, &Meas_Data, sizeof(Srv_Send_struct));
            // printf("%d %d after first read\n", Meas_Data.msg_type, cnt);

            if (Meas_Data.msg_type == MSGTYP_ACK)
            {
                if (Clnt_Data.cmd == CMD_DISABLE)
                {
                    printf("disable is written\n");
                    command_handler(CMD_SEND);
                }
                else
                {
                    printf("here\n");
                    // printf("acknowledment received\n");
                    bzero(&Meas_Data, sizeof(Srv_Send_struct));
                    cnt = read(clientSocket, &Meas_Data, sizeof(Srv_Send_struct));
                    // printf("%d %d after acknowledge read\n", Meas_Data.msg_type, cnt);

                    if (Meas_Data.msg_type == MSGTYP_DATA)
                    {
                        char sbuf1[256];
                        char sbuf2[256];
                        double_t timeADC = 0.0;
                        double_t timeTMPS = 0.0;
                        // printf("test text 4 %d \n", Meas_Data.nsamples);
                        for (k = 0; k < Meas_Data.nsamples; k++)
                        {

                            // if (Meas_Data.sid == 0 || Meas_Data.sid)
                            // seperating the adc data and tmps data
                            if (Meas_Data.sid[k] == 0 || Meas_Data.sid[k] == 1)
                            {
                                // printf("received data adc\n");
                                sprintf(sbuf1, " %d: adc time(ms) = %.3f value = %1.2f\n", printDataIndexADC, Meas_Data.stime[k] / 1000.0, Meas_Data.sval[k] / 100.0);
                                y0_new = Meas_Data.sval[k] / 100.0; // ADC
                                timeADC = Meas_Data.stime[k] / 1000.0;
                                timeTMPS = timeADC;
                                if (iteration % 50 == 0)
                                {
                                    // printf("printdataadc %d \n", printDataIndexADC);
                                    // PrintText(sbuf1, LOG_TEXT, ADC);
                                    printDataIndexADC++;
                                }
                                iteration++;
                            }
                            else if (Meas_Data.sid[k] == 2)
                            {
                                sprintf(sbuf2, " %d: tmps time(ms) = %.3f  value = %1.2f\n", printDataIndexTMPS, Meas_Data.stime[k] / 1000.0, Meas_Data.sval[k] / 1000.0);
                                // printf("received data tmps\n");
                                y1_new = Meas_Data.sval[k] / 1000.0; // RTC
                                timeTMPS = Meas_Data.stime[k] / 1000.0;
                                // PrintText(sbuf2, LOG_TEXT, TMPS);
                                printDataIndexTMPS++;
                            }

                            // Print_Received_Data(&Meas_Data);
                            // printf("printing k %d \n", k);
                            AutoScroll();
                            Plot_Update(y0_new, y1_new, timeADC, timeTMPS);

                            if (Clnt_Data.cmd == CMD_SEND)
                            {
                                graph_selection(sensor_status);
                                // if (Clnt_Data.param[ADC] == 1 && Clnt_Data.param[TMPS] == 1)
                                // {

                                //     // printf("graph selection %d\n", k);
                                //     graph_selection(ADC01TMPS_ID);
                                // }
                                // else if (Clnt_Data.param[ADC] == 1 && Clnt_Data.param[TMPS] == 0)
                                // {
                                //     graph_selection(ADC1_SENSOR_ID);
                                // }
                                // else if (Clnt_Data.param[ADC] == 0 && Clnt_Data.param[TMPS] == 1)
                                // {
                                //     graph_selection(TMPS_SENSOR_ID);
                                // }
                                // else if (Clnt_Data.param[ADC] == 0 && Clnt_Data.param[TMPS] == 0)
                                // {
                                //     graph_selection(NOSENSOR);
                                // }
                            }
                        }
                    }
                    // if (Clnt_Data.cmd == CMD_DISABLE)
                    // {
                    //     command_handler(CMD_SEND);
                    //     printf("send after disable\n");
                    // }
                    // if (Clnt_Data.cmd == CMD_ENABLE)
                    // {
                    //     command_handler(CMD_SEND);
                    // }
                    // else if (Clnt_Data.cmd == CMD_FRQ_CHANGE)
                    // {
                    //     command_handler(CMD_SEND);
                    // }
                    if (Clnt_Data.cmd == CMD_SEND)
                    {
                        printf("cmd send\n");
                        Clnt_Data.cmd == CMD_SEND;
                    }
                }
            }
            pthread_mutex_unlock(&ui_mutex);
            g_usleep(100000);
        }
    }
    return TRUE;
}

void cmd_callback(GtkWidget *widget,
                  GtkWidget *entry)
{
    const gchar *entry_text;
    entry_text = gtk_entry_get_text(GTK_ENTRY(entry));
    strncpy(Cmd_String, entry_text, CMD_LEN);
    Cmd_String[CMD_LEN - 1] = '\0';
    gtk_entry_set_text(GTK_ENTRY(entry), "");
    int lenCmd_String = strlen(Cmd_String);

    pthread_mutex_lock(&ui_mutex);

    // for a command with space
    char *str[12];
    char *temp;
    temp = strtok(Cmd_String, " ");
    str[0] = temp;

    int k = 1;
    while (temp)
    {
        temp = strtok(NULL, " \r\n");
        str[k] = temp;
        k++;
    }

    // connect to the server
    if (!strncmp(Cmd_String, "conn", 4))
    {
        int rc;
        if (Server_Connected == 0)
        {
            if (lenCmd_String == 4)
            {
                strcpy(Server_Name, "172.20.48.229"); // local server // later change it to actual server address
            }
            else if (lenCmd_String > 11)
            {
                strncpy(Server_Name, &Cmd_String[5], STR_MAX);
                Server_Name[STR_MAX - 1] = '\0';
            }
            else
            {
                SetInfoMessage("*** invalid server address");
                return;
            }
            printf("[%s]\n", Server_Name);
            rc = ClientConnect(Server_Name);
            if (rc == 0)
            {
                Server_Connected = 1;
                SetInfoMessage("+++ connected to server...");
            }
            else
            {
                SetInfoMessage("*** cannot connected to server");
            }
        }
        // Connect_to_Server(Cmd_String);
    }

    // disconnect the server
    else if (!strncmp(Cmd_String, "disconn", 7))
    {
        if (Server_Connected == 1)
        {
            command_handler(CMD_DISCONN);
            SetInfoMessage("*** client disconnected");
        }
        else
        {
            SetInfoMessage("*** client already disconnected");
        }
    }

    // start the measurement
    else if (!strncmp(Cmd_String, "start", 5))
    { // tx start
        if (Server_Connected == 1)
        {
            command_handler(CMD_SEND);
            PrintText("Measurement started\n", -1, ADC);
            PrintText("Measurement started\n", -1, TMPS);
            start_stop = 1;
        }
        else
        {
            SetInfoMessage("*** server not connected");
        }
    }
    // stop the measurement
    else if (!strncmp(Cmd_String, "stop", 4))
    {
        SetInfoMessage("+++ transfer stopped.");
        PrintText("Measurement stopped\n", -1, ADC);
        PrintText("Measurement stopped\n", -1, TMPS);
        start_stop = 0;
    }
    // disable particular server
    else if (!strcmp(str[0], "disable"))
    {
        if (Server_Connected == 1)
        {
            printf("length %d\n", lenCmd_String);
            if (lenCmd_String > strlen("disable"))
            {
                if (!strcmp(str[1], "adc"))
                {
                    Clnt_Data.param[0] = ADC1_SENSOR_ID;
                    sensor_status[ADC1_SENSOR_ID] = DEACTIVE;
                    command_handler(CMD_DISABLE);
                    printf("disable adc\n");
                }
                else if (!strcmp(str[1], "tmps"))
                {
                    Clnt_Data.param[0] = TMPS_SENSOR_ID;
                    sensor_status[TMPS_SENSOR_ID] = DEACTIVE;
                    command_handler(CMD_DISABLE);
                    printf("disable tmps\n");
                }
                else
                {
                    printf("invalid sensor\n");
                }
            }
        }
        else
        {
            SetInfoMessage("*** server not connected");
        }
    }

    // enable particular sensor
    else if (!strcmp(str[0], "enable"))
    {
        if (Server_Connected == 1)
        {
            if (lenCmd_String > strlen("enable"))
            {
                if (!strcmp(str[1], "adc"))
                {
                    printf("enable adc\n");
                    Clnt_Data.param[ADC] = 1;
                    command_handler(CMD_ENABLE);
                    printf("after enable adc\n");
                }
                else if (!strcmp(str[1], "tmps"))
                {
                    Clnt_Data.param[TMPS] = 1;
                    command_handler(CMD_ENABLE);
                    printf("enable tmps\n");
                }
                else
                {
                    printf("invalid sensor\n");
                }
            }
            else if (!strcmp(Cmd_String, "enable"))
            {
                Clnt_Data.param[ADC] = 1;
                Clnt_Data.param[TMPS] = 1;
                command_handler(CMD_ENABLE);
            }
            else
            {
                SetInfoMessage("*** server not connected");
            }
        }
    }

    // to change the measurement freq
    else if (!strcmp(str[0], "freq"))
    {
        if (Server_Connected == 1)
        {
            if (lenCmd_String > strlen("freq"))
            {
                int freq = atoi(str[2]);
                printf("%s %d\n", str[2], freq);
                if (!strcmp(str[1], "adc"))
                {
                    Clnt_Data.param[ADC] = freq;
                    Clnt_Data.param[2] = 0;
                    command_handler(CMD_FRQ_CHANGE);

                    printf("freq adc\n");
                }
                else if (!strcmp(str[1], "tmps"))
                {
                    Clnt_Data.param[TMPS] = freq;
                    Clnt_Data.param[2] = 1;
                    command_handler(CMD_FRQ_CHANGE);
                    printf("freq tmps\n");
                }
                else if (!strcmp(str[1], "all"))
                {
                    Clnt_Data.param[ADC] = freq;
                    Clnt_Data.param[TMPS] = freq;
                    Clnt_Data.param[2] = 2;
                    command_handler(CMD_FRQ_CHANGE);
                    printf("freq both\n");
                }
            }
            else
            {
                SetInfoMessage("*** server not connected");
            }
        }
    }

    // clear the text window and graph
    else if (!strncmp(Cmd_String, "clear", 5))
    {
        SetInfoMessage("window cleared\n");
        PrintText("", -1, ADC);  // clear the text window
        PrintText("", -1, TMPS); // clear the text window

        printDataIndexADC = 1;
        printDataIndexTMPS = 1;
        clear_screen = 1;

        slope_scale_remove_item(scale1, series1);
        slope_scale_remove_item(scale1, series2);
    }

    // exit the program
    else if (!strncmp(Cmd_String, "exit", 4))
    {
        printf("exit\n");
        exit(1);
    }

    // exit the program
    else if (!strncmp(Cmd_String, "help", 4))
    {
        PrintText("Help\n", BOLD_BLUE, ADC);                                                // clear the text window
        PrintText("start - start the measurement\n", LOG_TEXT, ADC);                        // clear the text window
        PrintText("stop - stop the measurement\n", LOG_TEXT, ADC);                          // clear the text window
        PrintText("freq adc/tmps 2 - change the freq of the adc or tmps\n", LOG_TEXT, ADC); // clear the text window
        PrintText("enable adc/tmps - enable adc or tmps sensor\n", LOG_TEXT, ADC);          // clear the text window
        PrintText("disable adc/tmps - disable adc or tmps sensor\n", LOG_TEXT, ADC);        // clear the text window
        PrintText("clear - clear the text window and graph\n", LOG_TEXT, ADC);              // clear the text window
        PrintText("exit - exit the program\n", LOG_TEXT, ADC);                              // exit the program
    }

    // invalid command
    else
    {
        SetInfoMessage("*** invalid command!");
    }

    pthread_mutex_unlock(&ui_mutex);
}
