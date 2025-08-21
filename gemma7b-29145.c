//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serv_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept client connections
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, (int *) &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Client communication
    char buffer[1024];
    memset(buffer, 0, 1024);

    // Receive client message
    int bytes_received = recv(newsockfd, buffer, 1024, 0);
    if (bytes_received < 0)
    {
        perror("Error receiving client message");
        exit(1);
    }

    // Print client message
    printf("Client: %s\n", buffer);

    // Send a response
    char response[1024];
    sprintf(response, "Server: Hello, %s!", buffer);

    // Send the response
    int bytes_sent = send(newsockfd, response, strlen(response), 0);
    if (bytes_sent < 0)
    {
        perror("Error sending response");
        exit(1);
    }

    // Close the connection
    close(newsockfd);

    return 0;
}