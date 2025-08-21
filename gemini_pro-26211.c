//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept a connection
    struct sockaddr_in cliaddr;
    socklen_t cliaddr_len = sizeof(cliaddr);
    int connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &cliaddr_len);
    if (connfd == -1) {
        perror("accept");
        exit(1);
    }

    // Read data from the client
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    int n = read(connfd, buffer, BUFFER_SIZE);
    if (n == -1) {
        perror("read");
        exit(1);
    }

    // Write data to the client
    char *msg = "Hello, world!";
    int m = write(connfd, msg, strlen(msg));
    if (m == -1) {
        perror("write");
        exit(1);
    }

    // Close the connection
    close(connfd);
    close(sockfd);

    return 0;
}