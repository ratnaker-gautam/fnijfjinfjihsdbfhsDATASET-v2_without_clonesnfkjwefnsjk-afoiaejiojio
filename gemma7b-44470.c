//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main()
{
    char buffer[BUFFER_SIZE];
    int sockfd, port, nread, target_port, i, j;
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 1);

    // Accept a connection
    struct sockaddr_in client_addr;
    int client_len = sizeof(client_addr);
    sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

    // Send and receive data
    nread = read(sockfd, buffer, BUFFER_SIZE);
    if (nread < 0)
    {
        perror("Error reading data");
        exit(1);
    }

    // Print the data
    printf("Received data: %s", buffer);

    // Send a response
    strcpy(buffer, "Hello, client!");
    nread = write(sockfd, buffer, strlen(buffer));
    if (nread < 0)
    {
        perror("Error writing data");
        exit(1);
    }

    // Close the connection
    close(sockfd);

    return 0;
}