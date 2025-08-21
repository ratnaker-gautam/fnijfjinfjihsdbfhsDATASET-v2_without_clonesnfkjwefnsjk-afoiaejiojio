//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: peaceful
// A tranquil TCP/IP echo server that greets clients with a harmonious melody.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 8888
#define MAX_CONNECTIONS 5

int main() {
    // Create a listening socket.
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options to allow reuse of the address.
    int optval = 1;
    if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the specified port.
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections.
    if (listen(listenfd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections.
    while (1) {
        struct sockaddr_in clientaddr;
        socklen_t clientaddr_len = sizeof(clientaddr);
        int connfd = accept(listenfd, (struct sockaddr *)&clientaddr, &clientaddr_len);
        if (connfd < 0) {
            perror("accept");
            continue;
        }

        // Send a greeting message to the client.
        const char *greeting = "Welcome to the tranquil echo server!\n";
        if (write(connfd, greeting, strlen(greeting)) < 0) {
            perror("write");
            close(connfd);
            continue;
        }

        // Continuously echo back any data received from the client.
        char buf[1024];
        while (1) {
            ssize_t n = read(connfd, buf, sizeof(buf));
            if (n < 0) {
                perror("read");
                close(connfd);
                break;
            } else if (n == 0) {
                // Client closed the connection.
                printf("Client closed the connection.\n");
                close(connfd);
                break;
            }

            // Echo back the data to the client.
            if (write(connfd, buf, n) < 0) {
                perror("write");
                close(connfd);
                break;
            }
        }
    }

    // Close the listening socket.
    close(listenfd);

    return 0;
}