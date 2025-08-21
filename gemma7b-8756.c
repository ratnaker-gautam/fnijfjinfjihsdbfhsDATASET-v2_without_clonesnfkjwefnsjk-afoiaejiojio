//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, port, n, server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    client_fd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (client_fd < 0)
    {
        perror("Error accepting client");
        exit(1);
    }

    // Send a message to the client
    n = write(client_fd, "Hello, client!", BUFFER_SIZE);
    if (n < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message from the client
    n = read(client_fd, buffer, BUFFER_SIZE);
    if (n < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the client's message
    printf("Client: %s\n", buffer);

    // Close the client socket
    close(client_fd);

    // Close the server socket
    close(sockfd);

    return 0;
}