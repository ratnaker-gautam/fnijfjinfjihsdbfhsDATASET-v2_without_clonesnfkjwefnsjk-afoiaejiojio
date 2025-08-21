//Gemma-7B DATASET v1.0 Category: Email Client ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER_SIZE];
    int bytes_received;
    int port = 50000;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 1);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Receive a message from the client
    bytes_received = recv(newsockfd, buffer, MAX_BUFFER_SIZE, 0);
    if (bytes_received < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the message from the client
    printf("Received message: %s\n", buffer);

    // Send a message to the client
    sprintf(buffer, "Hello, %s!", client_addr.sin_addr.s_addr);
    send(newsockfd, buffer, strlen(buffer), 0);

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}