//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>

// Define the port number for the server
#define PORT 8080

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept a connection
    struct sockaddr_in cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
    int newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &cli_len);
    if (newsockfd < 0) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read data from the client
    char buffer[256];
    memset(buffer, 0, sizeof(buffer));
    int n = read(newsockfd, buffer, sizeof(buffer) - 1);
    if (n < 0) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Write data to the client
    n = write(newsockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return EXIT_SUCCESS;
}