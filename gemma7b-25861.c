//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 8080

int main() {
    int sockfd, newsockfd, portnum;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept connections
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Send and receive data
    printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);
    while (1) {
        // Receive data
        int recv_len = recv(newsockfd, buffer, 1024, 0);
        if (recv_len > 0) {
            // Print data
            printf("Received: %s\n", buffer);
        } else if (recv_len == 0) {
            // Client disconnected
            printf("Client disconnected.\n");
            break;
        } else {
            // Error receiving data
            perror("Error receiving data");
            break;
        }

        // Send data
        printf("Sent: %s\n", buffer);
        send(newsockfd, buffer, strlen(buffer), 0);
    }

    // Close connections
    close(newsockfd);
    close(sockfd);

    return 0;
}