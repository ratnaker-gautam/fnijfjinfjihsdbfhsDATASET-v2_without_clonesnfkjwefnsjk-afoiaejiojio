//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER_SIZE];

    // Binding to a port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error in socket creation");
        exit(1);
    }

    // Setting up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Listening for clients
    listen(sockfd, 1);

    // Accepting a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error in accepting client connection");
        exit(1);
    }

    // Receiving data from the client
    recv(newsockfd, buffer, MAX_BUFFER_SIZE, 0);
    printf("Client: %s\n", buffer);

    // Sending data to the client
    sprintf(buffer, "Hello, %s!", client_addr.sin_addr.s_addr);
    send(newsockfd, buffer, strlen(buffer), 0);

    // Closing the client connection
    close(newsockfd);

    return 0;
}