//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int serverSocket, newSocket, bytesRecvd, numBytes;
    struct sockaddr_in address, remoteAddress;
    int addrlen = sizeof(address);
    char buffer[256];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        error("ERROR opening socket");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = inet_addr(argv[1]);
    address.sin_port = htons(PORT);
    if (bind(serverSocket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("ERROR on binding");
    }

    listen(serverSocket, 5);
    printf("Listening on %s:%d\n", argv[1], PORT);

    while (1) {
        newSocket = accept(serverSocket, (struct sockaddr *)&remoteAddress, &addrlen);
        if (newSocket < 0) {
            error("ERROR on accept");
        }

        bytesRecvd = recv(newSocket, buffer, 256, 0);
        if (bytesRecvd < 0) {
            error("ERROR receiving data");
        }

        printf("Received: %s\n", buffer);
        send(newSocket, "Message received!\n", 18, 0);
        close(newSocket);
    }

    return 0;
}