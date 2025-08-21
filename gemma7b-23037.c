//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: expert-level
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, port, i, n, recv_len;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_port = htons(8888);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept a connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive data
    recv_len = recv(newsockfd, buffer, BUFFER_SIZE, 0);
    if (recv_len < 0)
    {
        perror("Error receiving data");
        exit(1);
    }

    // Print data
    printf("Received data: %s", buffer);

    // Close the connection
    close(newsockfd);

    return 0;
}