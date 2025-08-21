//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// A simple TCP server program that listens on port 8080 and echoes back any data it receives
int main() {
    // Create a socket for listening
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port 8080
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);
    if (bind(listenfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(listenfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept the first incoming connection
    int connfd = accept(listenfd, NULL, NULL);
    if (connfd == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read data from the client
    char buffer[1024];
    int nbytes;
    while ((nbytes = read(connfd, buffer, sizeof(buffer))) > 0) {
        // Echo back the data to the client
        if (write(connfd, buffer, nbytes) == -1) {
            perror("write");
            return EXIT_FAILURE;
        }
    }

    // Close the connection
    close(connfd);
    close(listenfd);

    return EXIT_SUCCESS;
}