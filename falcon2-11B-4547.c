//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

int main() {
    // Define the socket address for the server
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(12345);

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket to listen for incoming connections
    if (bind(sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    if (listen(sock, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    int clientSock = accept(sock, (struct sockaddr*)NULL, NULL);
    if (clientSock == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Read data from the client
    char buffer[256];
    ssize_t bytesRead = read(clientSock, buffer, sizeof(buffer));
    if (bytesRead < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Send data to the client
    ssize_t bytesSent = write(clientSock, "Hello, client!", sizeof("Hello, client!"));
    if (bytesSent < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(clientSock);
    close(sock);

    return 0;
}