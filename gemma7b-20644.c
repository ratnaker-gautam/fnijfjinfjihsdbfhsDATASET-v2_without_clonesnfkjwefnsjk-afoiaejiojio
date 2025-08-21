//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CONN 100

int main() {
    int sockfd, newsockfd, port, client_addr_len, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Bind to a port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        client_addr_len = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);

        // Create a new socket for the client
        client_sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
        if (client_sockfd < 0) {
            perror("Error creating client socket");
            close(newsockfd);
            continue;
        }

        // Send a welcome message to the client
        write(client_sockfd, "Welcome to the C Network Topology Mapper!", 49);

        // Receive data from the client
        read(client_sockfd, buffer, 1024);

        // Print the data received from the client
        printf("Client: %s\n", buffer);

        // Close the client socket
        close(client_sockfd);

        // Close the new socket
        close(newsockfd);
    }

    return 0;
}