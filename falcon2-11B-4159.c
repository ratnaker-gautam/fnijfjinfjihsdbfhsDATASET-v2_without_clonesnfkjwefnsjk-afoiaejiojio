//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define POP3_RESPONSE_OK "+OK"

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <server> \n", argv[0]);
        return 1;
    }

    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(POP3_PORT);
    serverAddr.sin_addr.s_addr = inet_addr(argv[1]);

    int socketFD = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFD == -1) {
        printf("Failed to create socket\n");
        return 1;
    }

    int connectResult = connect(socketFD, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    if (connectResult == -1) {
        printf("Failed to connect to server\n");
        return 1;
    }

    char command[1024];
    sprintf(command, "USER %s\r\n", argv[1]);
    int sendResult = send(socketFD, command, strlen(command), 0);
    if (sendResult == -1) {
        printf("Failed to send command\n");
        return 1;
    }

    char response[1024];
    int recvResult = recv(socketFD, response, sizeof(response), 0);
    if (recvResult == -1) {
        printf("Failed to receive response\n");
        return 1;
    }

    if (strcmp(response, POP3_RESPONSE_OK) == 0) {
        printf("Login successful\n");
    } else {
        printf("Failed to login: %s\n", response);
    }

    close(socketFD);

    return 0;
}