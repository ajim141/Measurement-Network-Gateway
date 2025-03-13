#include "main.h"

uint32_t ClientConnect(char *srvname)
{
	struct sockaddr_in serverAddr;
	socklen_t addr_size;
	uint32_t rc;

	// Create the socket.
	clientSocket = socket(AF_INET, SOCK_STREAM, 0);
	// Configure settings of the server address
	//  Address family is internet
	serverAddr.sin_family = AF_INET;
	// Set port number, using htons function
	serverAddr.sin_port = htons(PORT);
	serverAddr.sin_addr.s_addr = inet_addr(srvname);
	memset(serverAddr.sin_zero, '\0', sizeof serverAddr.sin_zero);
	// Connect the socket to the server using the address
	addr_size = sizeof serverAddr;
	rc = connect(clientSocket, (struct sockaddr *)&serverAddr, addr_size);
	if (rc == 0)
	{
		printf("server connected\n");
	}
	return rc;
}

void ClientDisconnect()
{
	if (Server_Connected == 1)
	{
		Server_Connected = 0;
		close(clientSocket);
	}
}
