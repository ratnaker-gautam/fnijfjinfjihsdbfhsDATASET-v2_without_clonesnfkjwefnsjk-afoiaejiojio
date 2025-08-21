//GEMINI-pro DATASET v1.0 Category: Networking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main() {

    // Declare variables
    int listenfd, connfd, n;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;
    char buffer[1024];

    // Create a listening socket
    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listenfd, 10) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    while (1) {
        len = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &len);
        if (connfd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        n = read(connfd, buffer, sizeof(buffer));
        if (n == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        // Write data to the client
        n = write(connfd, buffer, n);
        if (n == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }

        // Close the connection
        close(connfd);
    }

    // Close the listening socket
    close(listenfd);

    return 0;
}