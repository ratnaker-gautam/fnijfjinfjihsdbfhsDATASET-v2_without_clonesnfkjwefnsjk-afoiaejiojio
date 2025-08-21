//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 8080
#define SERVER_NAME "localhost"

int main()
{
    int sockfd, port, n, server_fd;
    struct sockaddr_in server_addr, client_addr;
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_NAME);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    printf("Waiting for clients...\n");
    while (1)
    {
        // Accept a client connection
        client_addr.sin_port = htons(0);
        client_addr.sin_family = AF_INET;
        client_addr.sin_addr.s_addr = inet_addr("0.0.0.0");
        server_fd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);

        // Send a welcome message to the client
        n = write(server_fd, "Welcome to the server!", 20);
        if (n < 0)
        {
            perror("Error sending message");
            close(server_fd);
        }

        // Receive a message from the client
        n = read(server_fd, buf, 1024);
        if (n < 0)
        {
            perror("Error receiving message");
            close(server_fd);
        }

        // Print the message from the client
        printf("Client: %s\n", buf);

        // Close the connection with the client
        close(server_fd);
    }

    return 0;
}