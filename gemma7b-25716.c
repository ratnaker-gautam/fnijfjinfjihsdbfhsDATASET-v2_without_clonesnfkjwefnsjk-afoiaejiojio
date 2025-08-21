//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: single-threaded
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define PORT_RANGE 1024

int main()
{
    int sockfd, newsockfd, port, i, flag = 0;
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a message to the client
    port = ntohs(client_addr.sin_port);
    char message[256] = "Hello, client! You are connected to port ";
    write(newsockfd, message, sizeof(message));

    // Close the client connection
    close(newsockfd);

    // Scan for ports
    for (i = 0; i < PORT_RANGE; i++)
    {
        // Create a socket
        sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
        if (sockfd < 0)
        {
            perror("Error creating socket");
            exit(1);
        }

        // Connect to the port
        client_addr.sin_port = htons(i);
        if (connect(sockfd, (struct sockaddr *)&client_addr, sizeof(client_addr)) == 0)
        {
            // Send a message to the port
            message[0] = 'T';
            write(sockfd, message, 1);

            // Check if the port is open
            if (flag == 0)
            {
                flag = 1;
                printf("Port %d is open.\n", i);
            }
        }

        // Close the socket
        close(sockfd);
    }

    // Close the main socket
    close(sockfd);

    return 0;
}