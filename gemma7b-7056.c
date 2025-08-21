//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: Ken Thompson
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 128

int main()
{
    int sockfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    connfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
    if (connfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a ping message
    strcpy(buffer, "PING!");
    write(connfd, buffer, BUFFER_SIZE);

    // Receive a response
    read(connfd, buffer, BUFFER_SIZE);

    // Print the response
    printf("Received response: %s\n", buffer);

    // Close the connection
    close(connfd);

    return 0;
}