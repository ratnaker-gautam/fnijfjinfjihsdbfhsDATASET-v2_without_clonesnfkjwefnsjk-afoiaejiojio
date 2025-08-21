//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    while (1) {
        clientlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clientlen);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Read the message from the client
        memset(buffer, 0, sizeof(buffer));
        read(newsockfd, buffer, sizeof(buffer));

        // Process the message
        if (strcmp(buffer, "ON") == 0) {
            // Turn the light on
            printf("Turning the light on\n");
        } else if (strcmp(buffer, "OFF") == 0) {
            // Turn the light off
            printf("Turning the light off\n");
        } else {
            // Send an error message to the client
            memset(buffer, 0, sizeof(buffer));
            strcpy(buffer, "Invalid command");
            write(newsockfd, buffer, strlen(buffer));
        }

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}