//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, port, nbytes, client_addr_len, server_addr_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER_SIZE];

    // Bind a port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error binding port");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 10);

    // Accept a client connection
    client_addr_len = sizeof(client_addr);
    port = accept(sockfd, (struct sockaddr *)&client_addr, (int *)&client_addr_len);
    if (port < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a message to the client
    snprintf(buffer, MAX_BUFFER_SIZE, "Hello, client! Welcome to port %d.", port);
    nbytes = send(port, buffer, strlen(buffer), 0);
    if (nbytes < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message from the client
    nbytes = recv(port, buffer, MAX_BUFFER_SIZE, 0);
    if (nbytes < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the client's message
    printf("Client: %s\n", buffer);

    // Close the connection
    close(port);
    close(sockfd);

    return 0;
}