//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: innovative
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define PORT_NUMBER 8080

int main()
{
    int sockfd, newsockfd, portno, clilen, sin_port;
    struct sockaddr_in serv_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT_NUMBER));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT_NUMBER);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clilen);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clilen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Get the client's port number
    sin_port = ntohs(client_addr.sin_port);

    // Print the client's port number
    printf("Client port number: %d\n", sin_port);

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}