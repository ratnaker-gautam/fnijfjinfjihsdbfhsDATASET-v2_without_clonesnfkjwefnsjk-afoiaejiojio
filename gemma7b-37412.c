//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

#define PORT_NUM 8888

int main() {
    int sockfd, newsockfd, port, clientlen, flag = 0;
    char buffer[1024], hostname[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT_NUM));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_NUM);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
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

        // Get the client's hostname
        gethostname(hostname, sizeof(hostname));

        // Send a welcome message to the client
        sprintf(buffer, "Welcome to the server, %s!", hostname);
        write(newsockfd, buffer, strlen(buffer));

        // Receive data from the client
        read(newsockfd, buffer, 1024);

        // Print the data received from the client
        printf("Client: %s, Data: %s\n", hostname, buffer);

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}