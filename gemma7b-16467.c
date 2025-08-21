//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    // Create a UDP socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, htons(5000));
    if (sockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in sock_addr;
    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = htons(5000);
    if (bind(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr)) == -1)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming packets
    char buffer[MAX_BUFFER_SIZE];
    int len;
    while (1)
    {
        // Receive a packet
        len = recvfrom(sockfd, buffer, MAX_BUFFER_SIZE, 0, NULL, NULL);
        if (len > 0)
        {
            // Print the packet data
            printf("Received packet: %s\n", buffer);

            // Calculate the packet's delay
            int delay = rand() % 10;
            sleep(delay);

            // Send a response packet
            sendto(sockfd, buffer, len, 0, NULL, NULL);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}