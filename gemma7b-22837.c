//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 5

int main()
{
    int sockfd, i, n, port = 5000;
    char hostname[256];
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    servaddr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send a ping message to the server
    for (i = 0; i < MAX_PINGS; i++)
    {
        char msg[] = "Ping!";
        n = sendto(sockfd, msg, strlen(msg), 0, (struct sockaddr *)&servaddr, sizeof(servaddr));

        // Check if the message was sent successfully
        if (n < 0)
        {
            perror("Error sending message");
            exit(1);
        }

        // Receive the server's response
        char resp[256];
        n = recvfrom(sockfd, resp, sizeof(resp), 0, (struct sockaddr *)&servaddr, NULL);

        // Check if the response was received successfully
        if (n < 0)
        {
            perror("Error receiving response");
            exit(1);
        }

        // Print the server's response
        printf("Server's response: %s\n", resp);
    }

    // Close the socket
    close(sockfd);

    return 0;
}