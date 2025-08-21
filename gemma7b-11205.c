//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, j, nclients = 0, recv_len;
    char buffer[BUFFER_SIZE], hostname[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in my_addr;
    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(8888);
    if (bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Increment the number of clients
        nclients++;

        // Get the client's hostname
        gethostname(hostname, sizeof(hostname));

        // Print the client's hostname
        printf("Client %d connected: %s\n", nclients, hostname);

        // Send a welcome message to the client
        send(newsockfd, "Welcome to the C Network Topology Mapper!", BUFFER_SIZE, 0);

        // Receive a message from the client
        recv_len = recv(newsockfd, buffer, BUFFER_SIZE, 0);

        // Print the client's message
        printf("Client %d says: %s\n", nclients, buffer);

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}