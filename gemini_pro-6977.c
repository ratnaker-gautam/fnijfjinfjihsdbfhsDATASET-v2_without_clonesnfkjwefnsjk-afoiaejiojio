//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number
#define PORT 8080

// Main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the port number
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    int newsockfd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    while ((newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) != -1) {
        // Handle the incoming connection
        char buffer[256];
        memset(buffer, 0, sizeof(buffer));
        if (recv(newsockfd, buffer, sizeof(buffer), 0) == -1) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        // Print the received message
        printf("Received: %s\n", buffer);

        // Send a response back to the client
        const char *response = "Hello from the server!";
        if (send(newsockfd, response, strlen(response), 0) == -1) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}