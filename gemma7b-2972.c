//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 10

int main()
{
    int sockfd, i, numPings, pingStatus;
    struct sockaddr_in servAddr;
    char pingMessage[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));

    // Set up the server address
    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(8888);
    servAddr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send and receive ping messages
    numPings = 0;
    while (numPings < MAX_PINGS)
    {
        // Send a ping message
        sprintf(pingMessage, "Ping %d", numPings);
        send(sockfd, pingMessage, sizeof(pingMessage), 0);

        // Receive a ping message
        recv(sockfd, pingMessage, sizeof(pingMessage), 0);

        // Check if the ping was successful
        pingStatus = strcmp(pingMessage, "Pong");
        if (pingStatus == 0)
        {
            printf("Ping successful!\n");
        }
        else
        {
            printf("Ping failed!\n");
        }

        numPings++;
    }

    // Close the socket
    close(sockfd);

    return 0;
}