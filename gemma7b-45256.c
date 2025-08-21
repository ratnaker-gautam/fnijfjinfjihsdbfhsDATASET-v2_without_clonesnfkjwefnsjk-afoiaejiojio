//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 4096

int main()
{
    int sockfd, clientfd, serverfd, newsockfd;
    char buffer[MAX_BUFFER_SIZE];
    struct sockaddr_in client_addr, server_addr;
    socklen_t client_len, server_len;

    // Bind to a port
    serverfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (serverfd == -1)
    {
        perror("Error binding to port");
        exit(1);
    }

    // Listen for connections
    listen(serverfd, &client_addr);

    // Accept connections
    while (1)
    {
        clientfd = accept(serverfd, &client_addr, &client_len);
        if (clientfd == -1)
        {
            perror("Error accepting connection");
            continue;
        }

        // Create a new socket for the client
        newsockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
        if (newsockfd == -1)
        {
            perror("Error creating new socket");
            close(clientfd);
            continue;
        }

        // Transfer data between client and server
        while (1)
        {
            int bytes_read = read(clientfd, buffer, MAX_BUFFER_SIZE);
            if (bytes_read == 0)
            {
                break;
            }

            write(newsockfd, buffer, bytes_read);
        }

        // Close connections
        close(clientfd);
        close(newsockfd);
    }

    return 0;
}