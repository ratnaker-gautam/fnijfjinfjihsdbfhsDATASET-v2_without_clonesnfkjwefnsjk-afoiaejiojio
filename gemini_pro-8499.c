//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <math.h>

#define PORT 8080
#define MAX_LINE 1024

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to a port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept a connection
    int connfd;
    struct sockaddr_in cliaddr;
    socklen_t len = sizeof(cliaddr);
    connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
    if (connfd < 0) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read the message from the client
    char buffer[MAX_LINE];
    memset(buffer, 0, MAX_LINE);
    if (read(connfd, buffer, MAX_LINE) < 0) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Calculate the square root of the message
    double sqrt_value = sqrt(atof(buffer));

    // Send the square root back to the client
    char response[MAX_LINE];
    memset(response, 0, MAX_LINE);
    sprintf(response, "%f", sqrt_value);
    if (write(connfd, response, strlen(response)) < 0) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Close the connection
    close(connfd);
    close(sockfd);

    return EXIT_SUCCESS;
}