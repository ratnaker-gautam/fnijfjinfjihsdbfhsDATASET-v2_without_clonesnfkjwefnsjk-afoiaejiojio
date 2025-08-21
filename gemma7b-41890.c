//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <time.h>

#define MAX_PACKET_SIZE 1024
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    servaddr.sin_port = htons(5000);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    clientlen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client");
        exit(1);
    }

    // Send and receive packets
    while (1)
    {
        // Receive a packet
        int bytes_received = recv(newsockfd, buffer, MAX_PACKET_SIZE, 0);
        if (bytes_received < 0)
        {
            perror("Error receiving packet");
            break;
        }

        // Print the packet contents
        printf("Received packet of %d bytes:", bytes_received);
        printf("\n");

        // Send a packet
        int bytes_sent = send(newsockfd, buffer, bytes_received, 0);
        if (bytes_sent < 0)
        {
            perror("Error sending packet");
            break;
        }

        // Print the packet contents
        printf("Sent packet of %d bytes:", bytes_sent);
        printf("\n");

        // Check if the client has disconnected
        if (bytes_received == 0)
        {
            break;
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}