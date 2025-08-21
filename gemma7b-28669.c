//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>

#define LISTEN_PORT 8888
#define BUFFER_SIZE 1024

int main() {
    int listenfd, clientfd, proxyfd, sockfd;
    struct sockaddr_in clientSock, proxySock, serverSock;
    char buffer[BUFFER_SIZE];

    // Create a listening socket
    listenfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (listenfd < 0) {
        perror("Error creating listening socket");
        exit(1);
    }

    // Bind the listening socket to the port
    if (bind(listenfd, (struct sockaddr *)&serverSock, sizeof(serverSock)) < 0) {
        perror("Error binding listening socket");
        exit(1);
    }

    // Listen for client connections
    while (1) {
        // Accept a client connection
        clientfd = accept(listenfd, (struct sockaddr *)&clientSock, NULL);
        if (clientfd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Create a proxy socket
        proxyfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
        if (proxyfd < 0) {
            perror("Error creating proxy socket");
            close(clientfd);
            continue;
        }

        // Connect the proxy socket to the server
        if (connect(proxyfd, (struct sockaddr *)&clientSock, sizeof(clientSock)) < 0) {
            perror("Error connecting proxy socket");
            close(clientfd);
            close(proxyfd);
            continue;
        }

        // Transfer data between client and server
        while (1) {
            // Read data from the client
            int readBytes = read(clientfd, buffer, BUFFER_SIZE);
            if (readBytes < 0) {
                perror("Error reading from client");
                break;
            }

            // Write data to the proxy
            write(proxyfd, buffer, readBytes);

            // Read data from the proxy
            readBytes = read(proxyfd, buffer, BUFFER_SIZE);
            if (readBytes < 0) {
                perror("Error reading from proxy");
                break;
            }

            // Write data to the client
            write(clientfd, buffer, readBytes);
        }

        // Close the client and proxy sockets
        close(clientfd);
        close(proxyfd);
    }

    return 0;
}