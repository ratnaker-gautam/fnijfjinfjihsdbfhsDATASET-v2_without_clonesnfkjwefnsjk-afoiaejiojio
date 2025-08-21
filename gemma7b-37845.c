//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <string.h>

#define MAX_CONNECTIONS 5

int main() {
    int sockfd, newsockfd, client_sockaddr_len;
    char buffer[1024];

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));

    // Bind the socket to a port
    if (bind(sockfd, NULL, 0) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    while (1) {
        // Accept a connection
        newsockfd = accept(sockfd, (struct sockaddr *)&client_sockaddr_len, NULL);

        // Send a welcome message
        write(newsockfd, "Welcome to the traffic light controller!", 39);

        // Receive the traffic light status
        read(newsockfd, buffer, 1024);

        // Process the traffic light status
        switch (buffer[0]) {
            case 'R':
                printf("Red light is on.\n");
                break;
            case 'Y':
                printf("Yellow light is on.\n");
                break;
            case 'G':
                printf("Green light is on.\n");
                break;
            default:
                printf("Invalid traffic light status.\n");
                break;
        }

        // Close the connection
        close(newsockfd);
    }

    return 0;
}