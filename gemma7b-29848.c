//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: satisfied
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_PINGS 5

int main()
{
    int sockfd, port = 53000, numPings = 0, pingStatus = 0;
    struct sockaddr_in serverAddr;
    char pingMessage[1024] = "Ping!";
    char receiveMessage[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Set up the server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
    {
        perror("Error connecting to server");
        return 1;
    }

    // Send and receive ping messages
    for (numPings = 0; numPings < MAX_PINGS; numPings++)
    {
        // Send the ping message
        send(sockfd, pingMessage, sizeof(pingMessage), 0);

        // Receive the ping message
        recv(sockfd, receiveMessage, sizeof(receiveMessage), 0);

        // Check if the ping was successful
        if (strcmp(receiveMessage, "Pong!") == 0)
        {
            pingStatus = 1;
        }
    }

    // Close the socket
    close(sockfd);

    // Print the ping status
    if (pingStatus)
    {
        printf("Ping successful!\n");
    }
    else
    {
        printf("Ping failed.\n");
    }

    return 0;
}