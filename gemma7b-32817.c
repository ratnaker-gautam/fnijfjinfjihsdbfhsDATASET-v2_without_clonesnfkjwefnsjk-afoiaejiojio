//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: synchronous
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PINGS 10
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, port, n, i, status;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;

    // Define the port number
    port = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send and receive pings
    for (i = 0; i < MAX_PINGS; i++)
    {
        // Send a ping message
        sprintf(buffer, "Ping!");
        n = sendto(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
        if (n < 0)
        {
            perror("Error sending ping");
            exit(1);
        }

        // Receive the ping reply
        n = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&server_addr, NULL);
        if (n < 0)
        {
            perror("Error receiving ping");
            exit(1);
        }

        // Print the ping reply
        printf("Ping reply: %s\n", buffer);
    }

    // Close the socket
    close(sockfd);

    return 0;
}