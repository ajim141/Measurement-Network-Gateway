// client send commands should be handled here

#include "main.h"

#define ADC 0
#define TMPS 1

void command_handler(int command)
{
    switch (command)
    {
    case CMD_SEND:
        if (Server_Connected != 1)
        {
            SetInfoMessage("*** invalid command! Establish the connect first.");
        }
        else
        {
            if (clear_screen == 1)
            {
                PrintText("--- Measurements\n\n", -1, ADC);
                PrintText("--- Measurements\n\n", -1, TMPS);
                clear_screen = 0;
            }
            SetInfoMessage("+++ transfer begin...");
            Clnt_Data.cmd = CMD_SEND;
        }
        break;

    case CMD_DISABLE:
        // *sensor = NOSENSOR;
        printf("cmd disable \n");
        Clnt_Data.cmd = CMD_DISABLE;
        break;

    case CMD_ENABLE:
        Clnt_Data.cmd = CMD_ENABLE;
        break;

    case CMD_FRQ_CHANGE:
        Clnt_Data.cmd = CMD_FRQ_CHANGE;
        break;

    case CMD_DISCONN:
        ClientDisconnect();
        Do_Data_Transfer = 0;

        SetInfoMessage("+++ connection closed.");

        break;

    case CMD_SHUTDOWN:
        Clnt_Data.cmd = CMD_SHUTDOWN;
        break;

    case CMD_TEST:

        break;
    case CMD_LED:
        Clnt_Data.cmd = CMD_LED;
        break;
    }
}
