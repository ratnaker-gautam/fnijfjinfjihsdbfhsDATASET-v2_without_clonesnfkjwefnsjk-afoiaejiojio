//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8888

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    printf("Listening for connections on port %d...\n", PORT);
    for (;;)
    {
        // Accept a connection
        struct sockaddr_in cliaddr;
        int clilen = sizeof(cliaddr);
        int newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);

        // Send a welcome message
        write(newsockfd, "Welcome to the peaceful port scanner!", 40);

        // Receive data from the client
        read(newsockfd, buf, 1024);

        // Print the data
        printf("Received data from client: %s\n", buf);

        // Close the connection
        close(newsockfd);
    }

    return 0;
}