//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>

int main()
{
    int sockfd, port, n, i, server_port, client_port;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_port = 8080;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    n = listen(sockfd, 1);
    if (n < 0)
    {
        perror("Error listening for clients");
        exit(1);
    }

    // Accept a client connection
    client_port = ntohs(((struct sockaddr_in *)&client_addr)->sin_port);
    client_addr.sin_family = AF_INET;
    if (accept(sockfd, (struct sockaddr *)&client_addr, NULL) < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a message to the client
    sprintf(buffer, "Hello, client from port %d!", client_port);
    send(sockfd, buffer, strlen(buffer), 0);

    // Close the client connection
    close(sockfd);

    return 0;
}