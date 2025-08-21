//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, portno = 8080, clientlen;
    char buffer[MAX_BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        // Accept a client connection
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Receive data from the client
        clientlen = recv(newsockfd, buffer, MAX_BUFFER_SIZE, 0);
        if (clientlen < 0) {
            perror("Error receiving data");
            close(newsockfd);
            continue;
        }

        // Print the data received from the client
        printf("Received: %s", buffer);

        // Send data back to the client
        send(newsockfd, buffer, clientlen, 0);

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}