//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

// Function to calculate subnet mask
int calculateSubnetMask(int subnetMask)
{
    int mask = 0;
    int i = 0;

    while (mask < subnetMask)
    {
        mask |= 1 << i;
        i++;
    }

    return mask;
}

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serverSock, clientSock;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));

    // Bind the socket to the server port
    serverSock.sin_port = htons(SERVER_PORT);
    bind(sockfd, (struct sockaddr *)&serverSock, sizeof(serverSock));

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        newsockfd = accept(sockfd, (struct sockaddr *)&clientSock, &clientlen);

        // Receive client input
        recv(newsockfd, buffer, BUFFER_SIZE, 0);

        // Calculate subnet mask
        int subnetMask = calculateSubnetMask(atoi(buffer));

        // Send subnet mask to client
        send(newsockfd, &subnetMask, sizeof(int), 0);

        // Close client connection
        close(newsockfd);
    }

    return 0;
}