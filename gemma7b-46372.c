//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 5

int main()
{
    int sockfd, port, i, status, count = 0;
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Define the port number
    port = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Initialize the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    // Send and receive pings
    for (i = 0; i < MAX_PINGS; i++)
    {
        // Send a ping message
        sprintf(buffer, "Ping!");
        sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        // Receive the ping response
        recvfrom(sockfd, buffer, 1024, 0, (struct sockaddr *)&server_addr, NULL);

        // Print the response
        printf("Ping response: %s\n", buffer);

        count++;
    }

    // Print the number of successful pings
    printf("Number of successful pings: %d\n", count);

    // Close the socket
    close(sockfd);

    return 0;
}