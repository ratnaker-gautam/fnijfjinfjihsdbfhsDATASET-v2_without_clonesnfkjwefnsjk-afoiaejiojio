//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 10
#define TIMEOUT 2

int main() {
    int sockfd, i, j, ping_count = 0, err;
    struct sockaddr_in servaddr, clientaddr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    servaddr.sin_port = htons(8888);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    for (i = 0; i < MAX_PINGS; i++) {
        // Accept a client connection
        clientaddr.sin_port = htons(0);
        if (accept(sockfd, (struct sockaddr *)&clientaddr, NULL) < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Send a ping message
        sprintf(buffer, "Ping!");
        write(sockfd, buffer, sizeof(buffer));

        // Receive a ping response
        read(sockfd, buffer, sizeof(buffer));

        // Increment the ping count
        ping_count++;

        // Close the client connection
        close(sockfd);
    }

    // Print the number of pings
    printf("Total number of pings: %d\n", ping_count);

    // Close the socket
    close(sockfd);

    return 0;
}