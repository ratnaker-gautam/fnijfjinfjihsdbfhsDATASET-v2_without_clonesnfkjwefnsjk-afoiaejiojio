//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, valread;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &valread, sizeof(valread));

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (const struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 1) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    clilen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen);
    if (newsockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Receive data from the client
    valread = read(newsockfd, buffer, sizeof(buffer));
    if (valread < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Print the data received from the client
    printf("Data received from the client: %s\n", buffer);

    // Send data to the client
    const char *message = "Hello from the server!\n";
    if (write(newsockfd, message, strlen(message)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Close the client socket
    close(newsockfd);

    // Close the server socket
    close(sockfd);

    return 0;
}