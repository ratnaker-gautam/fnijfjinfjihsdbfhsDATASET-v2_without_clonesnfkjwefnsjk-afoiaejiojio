//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 10

int main()
{
    int sockfd, port = 53001, i, j, numPings = MAX_PINGS;
    struct sockaddr_in servAddr;
    char buf[1024];
    int pingStatus = 0;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(port);
    servAddr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send and receive pings
    for (i = 0; i < numPings; i++)
    {
        // Send a ping
        sprintf(buf, "Ping!");
        sendto(sockfd, buf, strlen(buf), 0, (struct sockaddr *)&servAddr, sizeof(servAddr));

        // Receive a ping response
        recvfrom(sockfd, buf, 1024, 0, (struct sockaddr *)&servAddr, NULL);

        // Check if the ping was successful
        if (strcmp(buf, "Pong!") == 0)
        {
            pingStatus = 1;
        }
    }

    // Print the ping status
    if (pingStatus)
    {
        printf("All pings successful!\n");
    }
    else
    {
        printf("There were errors with the pings.\n");
    }

    // Close the socket
    close(sockfd);

    return 0;
}