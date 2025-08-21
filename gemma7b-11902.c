//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

int main()
{
    int sockfd, port = 8080, client_len, flags = 0;
    char buffer[1024] = "Client says hello!";
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, &client_len);

    // Accept a client connection
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(port);
    if ((client_len = accept(sockfd, (struct sockaddr *)&client_addr, NULL)) < 0)
    {
        perror("Error accepting client connection");
        return 1;
    }

    // Send a message to the client
    write(client_len, buffer, sizeof(buffer));

    // Close the client connection
    close(client_len);

    // Close the socket
    close(sockfd);

    return 0;
}