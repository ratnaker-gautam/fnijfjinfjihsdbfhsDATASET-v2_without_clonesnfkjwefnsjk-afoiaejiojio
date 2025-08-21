//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[MAX_BUFFER_SIZE];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Binding server to a port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listening for client connections
    listen(sockfd, 1);

    // Client connection
    int clientfd;
    struct sockaddr_in cliaddr;
    socklen_t clientlen;
    clientfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clientlen);

    // Sending a welcome message
    char welcome[] = "Welcome to the C Simple Web Server!";
    send(clientfd, welcome, strlen(welcome), 0);

    // Receiving client data
    int bytes_read = recv(clientfd, buffer, MAX_BUFFER_SIZE, 0);

    // Printing client data
    printf("Client: %s\n", buffer);

    // Closing client connection
    close(clientfd);

    // Closing server socket
    close(sockfd);

    return 0;
}