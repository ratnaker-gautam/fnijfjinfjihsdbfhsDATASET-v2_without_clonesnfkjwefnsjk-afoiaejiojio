//Gemma-7B DATASET v1.0 Category: Data recovery tool ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serverSock, clientSock;
    char buffer[MAX_BUFFER_SIZE];
    int data_length;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serverSock.sin_family = AF_INET;
    serverSock.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&serverSock, sizeof(serverSock)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    clientlen = sizeof(clientSock);
    newsockfd = accept(sockfd, (struct sockaddr *)&clientSock, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Receive data from the client
    data_length = recv(newsockfd, buffer, MAX_BUFFER_SIZE, 0);
    if (data_length < 0)
    {
        perror("Error receiving data");
        exit(1);
    }

    // Print the data
    printf("Data received: %s", buffer);

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}