//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

int main()
{
    int sockfd, newsockfd, portnum, clientlen;
    char buffer[1024];
    struct sockaddr_in serv_addr, client_addr;

    // Define the port number
    portnum = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portnum));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to the port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portnum);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a welcome message to the client
    sprintf(buffer, "Welcome to the C Simple Web Server, %s!", client_addr.sin_addr.s_addr);
    send(newsockfd, buffer, strlen(buffer), 0);

    // Receive data from the client
    recv(newsockfd, buffer, 1024, 0);

    // Print the data received from the client
    printf("Client: %s\n", buffer);

    // Close the client connection
    close(newsockfd);

    return 0;
}