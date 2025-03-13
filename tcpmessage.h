/*
 * tcpmessage.h
 *
 *  Created on: Sep 22, 2022
 *      Author: mueller
 */

// #define SEND            0X01
// #define DISABLE         0X02
// #define ENABLE          0X03
// #define FRQ_CHANGE      0X04
// #define MSGTYP_DATA         0X11
// #define MSGTYP_ACK          0X12
// #define MSGTYP_ERR          0X13

#ifndef TCPMESSAGE_H_
#define TCPMESSAGE_H_

#define PORT 50012  // change the port number later
#define MAX_SAMPLES 100 

uint32_t clientSocket;
volatile uint32_t Server_Connected;

// message types
#define MSGTYP_DATA         0X11
#define MSGTYP_ACK          0X12
#define MSGTYP_ERR          0X13

typedef struct {
	uint32_t msg_type;
	uint32_t nsamples;
    uint32_t sid[MAX_SAMPLES];
	uint32_t stime[MAX_SAMPLES];
	uint32_t sval[MAX_SAMPLES];
} Srv_Send_struct;

#define MAX_PARAMS  3
typedef struct {
	unsigned uint32_t cmd;
	unsigned uint32_t param[MAX_PARAMS];
} Clnt_Send_struct;

uint32_t ClientConnect(char *srvname);
void ClientDisconnect();

#endif /* TCPMESSAGE_H_ */
