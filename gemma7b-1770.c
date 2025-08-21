//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define HOST_NAME "localhost"
#define PORT_NUM 50001
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, connfd, bytes_read, flags, status;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(5));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(PORT_NUM);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    connfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (connfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Read data from the client
    bytes_read = read(connfd, buffer, BUFFER_SIZE);
    if (bytes_read < 0)
    {
        perror("Error reading data");
        exit(1);
    }

    // Print the data to the console
    printf("Received data: %s\n", buffer);

    // Send a response to the client
    flags = send(connfd, "Hello, client!", 13, 0);
    if (flags < 0)
    {
        perror("Error sending data");
        exit(1);
    }

    // Close the connection
    close(connfd);

    return 0;
}