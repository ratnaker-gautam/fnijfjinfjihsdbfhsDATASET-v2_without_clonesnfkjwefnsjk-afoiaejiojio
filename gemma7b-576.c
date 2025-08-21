//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <time.h>

#define MAX_PACKET_SIZE 1024

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAX_PACKET_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));

    // Bind the socket to a port
    servaddr.sin_port = htons(5000);
    bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Listen for connections
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);

    // Send and receive packets
    while (1)
    {
        // Receive a packet
        recv(newsockfd, buffer, MAX_PACKET_SIZE, 0);

        // Print the packet contents
        printf("Received packet from %s: ", inet_ntoa(cliaddr.sin_addr));
        printf("Packet size: %d bytes\n", strlen(buffer));

        // Send a response
        send(newsockfd, buffer, MAX_PACKET_SIZE, 0);

        // Check if the client has disconnected
        if (recv(newsockfd, buffer, 1, 0) == 0)
        {
            break;
        }
    }

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}