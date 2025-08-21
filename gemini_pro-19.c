//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: safe
// Simple HTTP Proxy
// Listens on localhost:8080 and forwards requests to a remote server
// (C) 2022 David Lettier
// MIT License

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

int main() {
    // Create a listening socket
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        return 1;
    }

    // Bind the socket to the local address and port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(8080);
    if (bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(listenfd, 10) == -1) {
        perror("listen");
        return 1;
    }

    // Accept incoming connections
    while (1) {
        int connfd = accept(listenfd, NULL, NULL);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        // Create a socket to connect to the remote server
        int remotefd = socket(AF_INET, SOCK_STREAM, 0);
        if (remotefd == -1) {
            perror("socket");
            close(connfd);
            continue;
        }

        // Connect the socket to the remote server
        struct sockaddr_in remoteaddr;
        memset(&remoteaddr, 0, sizeof(remoteaddr));
        remoteaddr.sin_family = AF_INET;
        remoteaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        remoteaddr.sin_port = htons(8000);
        if (connect(remotefd, (struct sockaddr *) &remoteaddr, sizeof(remoteaddr)) == -1) {
            perror("connect");
            close(connfd);
            close(remotefd);
            continue;
        }

        // Forward data between the client and the remote server
        char buf[BUF_SIZE];
        while (1) {
            // Read data from the client
            ssize_t nread = recv(connfd, buf, BUF_SIZE, 0);
            if (nread == -1) {
                perror("recv");
                break;
            } else if (nread == 0) {
                // Client closed the connection
                break;
            }

            // Send data to the remote server
            ssize_t nwritten = send(remotefd, buf, nread, 0);
            if (nwritten == -1) {
                perror("send");
                break;
            }
        }

        // Close the connections
        close(connfd);
        close(remotefd);
    }

    // Close the listening socket
    close(listenfd);

    return 0;
}