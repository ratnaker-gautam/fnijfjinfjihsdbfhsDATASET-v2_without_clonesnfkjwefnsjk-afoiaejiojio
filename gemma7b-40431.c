//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>

#define MAX_CONN 10

int main() {
    int sockfd, newsockfd, port, numClients = 0;
    char buffer[1024];

    // Define the port number for the traffic light controller
    port = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));

    // Bind the socket to the port
    if (bind(sockfd, NULL, 0) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        // Accept a client connection
        newsockfd = accept(sockfd, NULL, NULL);

        // Increment the number of clients
        numClients++;

        // Send a welcome message to the client
        write(newsockfd, "Welcome to the traffic light controller!", 39);

        // Receive the client's message
        read(newsockfd, buffer, 1024);

        // Process the client's message
        switch (buffer[0]) {
            case 'R':
                printf("Red light is on!\n");
                break;
            case 'Y':
                printf("Yellow light is on!\n");
                break;
            case 'G':
                printf("Green light is on!\n");
                break;
            default:
                printf("Invalid message.\n");
                break;
        }

        // Send a response to the client
        write(newsockfd, "Message received.", 19);

        // Close the client connection
        close(newsockfd);

        // Decrement the number of clients
        numClients--;
    }

    return 0;
}