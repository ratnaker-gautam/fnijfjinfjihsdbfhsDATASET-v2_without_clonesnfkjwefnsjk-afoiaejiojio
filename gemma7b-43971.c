//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, clientfd, serverfd;
    struct sockaddr_in client_addr, server_addr;
    char buffer[MAX_BUFFER_SIZE];

    // Bind to a port
    serverfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (serverfd == -1)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(serverfd, 10);

    // Accept a connection
    clientfd = accept(serverfd, (struct sockaddr *)&client_addr, NULL);
    if (clientfd == -1)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Read data from client
    int bytes_read = read(clientfd, buffer, MAX_BUFFER_SIZE);
    if (bytes_read == -1)
    {
        perror("Error reading data");
        exit(1);
    }

    // Write data to server
    int bytes_written = write(serverfd, buffer, bytes_read);
    if (bytes_written == -1)
    {
        perror("Error writing data");
        exit(1);
    }

    // Close connections
    close(clientfd);
    close(serverfd);

    return 0;
}