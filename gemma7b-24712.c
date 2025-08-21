//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: shape shifting
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_PINGS 10

int main()
{
    char hostname[256] = "localhost";
    int port = 53000;
    int numPings = 0;
    int pingStatus = 0;
    struct sockaddr_in sockAddr;
    int sockFd;

    // Socket setup
    sockFd = socket(AF_INET, SOCK_DGRAM, htons(port));
    memset(&sockAddr, 0, sizeof(sockAddr));
    sockAddr.sin_family = AF_INET;
    sockAddr.sin_port = htons(port);
    sockAddr.sin_addr.s_addr = inet_addr(hostname);

    // Sending ping packets
    for (numPings = 0; numPings < MAX_PINGS; numPings++)
    {
        char pingMessage[] = "Ping!";
        sendto(sockFd, pingMessage, sizeof(pingMessage), NULL, (struct sockaddr *)&sockAddr, sizeof(sockAddr));

        // Receiving ping responses
        char responseMessage[256];
        recvfrom(sockFd, responseMessage, sizeof(responseMessage), NULL, (struct sockaddr *)&sockAddr, NULL);

        // Checking for successful ping
        if (strcmp(responseMessage, "Pong!") == 0)
        {
            pingStatus = 1;
            printf("Ping successful!\n");
        }
        else
        {
            pingStatus = 0;
            printf("Ping failed.\n");
        }
    }

    // Closing socket
    close(sockFd);

    // Displaying ping results
    if (pingStatus)
    {
        printf("Overall ping status: successful.\n");
    }
    else
    {
        printf("Overall ping status: failed.\n");
    }

    return 0;
}