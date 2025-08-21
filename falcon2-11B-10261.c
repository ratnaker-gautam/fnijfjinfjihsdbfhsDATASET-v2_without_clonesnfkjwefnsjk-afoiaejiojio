//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <strings.h>

#define BUFFER_SIZE 1024
#define PORT 25

int main(int argc, char *argv[]) {
    struct sockaddr_in serverAddr;
    int serverSock, bytesSent;
    char buffer[BUFFER_SIZE];
    char *message = "From: user@example.com\r\nTo: recipient@example.com\r\nSubject: Test\r\n\r\nHello, World!\r\n";

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <server> <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    memset((void *)&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr(argv[1]);

    serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock < 0) {
        fprintf(stderr, "Failed to create socket\n");
        exit(EXIT_FAILURE);
    }

    if (connect(serverSock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        fprintf(stderr, "Failed to connect to server\n");
        exit(EXIT_FAILURE);
    }

    bytesSent = write(serverSock, message, strlen(message));
    if (bytesSent < 0) {
        fprintf(stderr, "Failed to send message\n");
        exit(EXIT_FAILURE);
    }

    close(serverSock);

    return 0;
}