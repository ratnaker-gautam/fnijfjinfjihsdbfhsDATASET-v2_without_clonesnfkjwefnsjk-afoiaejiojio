//Gemma-7B DATASET v1.0 Category: Building a HTTP Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, port, n, client_len, server_len;
    char buffer[MAX_BUFFER_SIZE];
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Binding to a port
    port = 8080;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listening for clients
    client_len = sizeof(client_addr);
    while (1)
    {
        // Accept client connection
        n = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (n == -1)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Receiving client message
        recv(n, buffer, MAX_BUFFER_SIZE, 0);
        printf("Client: %s\n", buffer);

        // Sending server response
        sprintf(buffer, "Server: Hello, %s!", client_addr.sin_addr.s_addr);
        send(n, buffer, strlen(buffer), 0);

        // Closing client connection
        close(n);
    }

    return 0;
}