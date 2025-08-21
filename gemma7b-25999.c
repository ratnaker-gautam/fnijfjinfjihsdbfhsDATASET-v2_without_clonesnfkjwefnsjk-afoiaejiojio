//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: genius
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>

#define SERVER_PORT 8080
#define MAX_PACKET_SIZE 1024

int main()
{
    int sockfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAX_PACKET_SIZE];
    int n, i;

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

    // Send and receive packets
    n = read(connfd, buffer, MAX_PACKET_SIZE);
    if (n < 0)
    {
        perror("Error reading data");
        exit(1);
    }

    printf("Received packet: %s\n", buffer);

    // Send a reply
    for (i = 0; i < n; i++)
    {
        buffer[i] = 'R';
    }
    write(connfd, buffer, n);

    // Close the connection
    close(connfd);

    return 0;
}