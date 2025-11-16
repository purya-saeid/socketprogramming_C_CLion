#include<winsock2.h>
#include <WS2tcpip.h>
#include <stdio.h>

#pragma comment(lib,"ws2_32.lib")


int main(void) {

	HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE);
    WSADATA wsa;
	WORD aa = 0x0202;
	SOCKET s;
	struct sockaddr_in server;
	char* message, server_reply[2000];
	int recv_size;
	char* hostname = "www.google.com";
	char ip[INET6_ADDRSTRLEN];
	struct hostent* he;
	struct in_addr** addr_list;
	struct addrinfo * result = NULL;
	int i;

	printf("\nInitialising Winsock...");
	if (WSAStartup(aa, &wsa) != 0)
	{
		 printf("Failed. Error Code : %d", WSAGetLastError());
		return 1;
	}

	printf("Initialised.\n");

	struct addrinfo hints;
	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_INET;        // IPv4 only
	hints.ai_socktype = SOCK_STREAM;  // TCP

	// int res = getaddrinfo(hostname, "80", &hints, &result);
	// if (res != 0)
	// {
	// 	//gethostbyname failed
	// 	printf("gethostbyname failed : %d", WSAGetLastError());
	// 	return 1;
	// }
	//
	// //Cast the h_addr_list to in_addr , since h_addr_list also has the ip address in long format only
	// struct sockaddr_in* ipv4 = (struct sockaddr_in*)result->ai_addr;
	//
	// InetNtop(AF_INET, &ipv4->sin_addr, ip, sizeof(ip));
	//
	// printf("%s resolved to : %s\n", hostname, ip);



	//Create a socket
	if ((s = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET)
	{
		printf("Could not create socket : %d", WSAGetLastError());
	}

	printf("Socket created.\n");


	// Correct inet_pton usage:
	if (inet_pton(AF_INET, "127.0.0.1", &server.sin_addr) <= 0) {
		printf("Invalid address or address not supported\n");
		return 1;
	}
	server.sin_family = AF_INET;
	server.sin_port = htons(2000);

	//Connect to remote server
	if (connect(s, (struct sockaddr*)&server, sizeof(server)) < 0)
	{
		puts("connect error");
		printf(" Connection failed: %d\n", WSAGetLastError());
		closesocket(s);
		WSACleanup();
		return 1;
	}
	SetConsoleTextAttribute(hconsole, 2);
	puts("Connected");
	SetConsoleTextAttribute(hconsole, 7);

	int messagecount = 0;
	while (messagecount < 1000) {

		printf("Enter your message: ");
		message = malloc(2000);
		if (!message) {
			printf("malloc failed\n");
			return 1;
		}
		fgets(message, 2000, stdin);

		// remove newline if present
		message[strcspn(message, "\n")] = '\0';

		//Send some data
		int sres = send(s, message, strlen(message), 0);
		if (sres == SOCKET_ERROR) {
			printf("Send failed: %d\n", WSAGetLastError());
			free(message);
			break;
		}
		// if (send(s, message, strlen(message), 0) < 0)
		// {
		// 	puts("Send failed");
		// 	free(message);
		// 	return 1;
		// }
		SetConsoleTextAttribute(hconsole, 2);
		puts("Data Send\n");
		SetConsoleTextAttribute(hconsole, 7);

		//Receive a reply from the server
		if ((recv_size = recv(s, server_reply, 2000, 0)) == SOCKET_ERROR)
		{
			puts("recv failed");
		}

		puts("Reply received\n");

		//Add a NULL terminating character to make it a proper string before printing
		server_reply[recv_size] = '\0';
		SetConsoleTextAttribute(hconsole, 6);
		puts(server_reply);
		SetConsoleTextAttribute(hconsole, 7);

		messagecount ++;
		free(message);
	}


	closesocket(s);
	WSACleanup();

    return 0;
}