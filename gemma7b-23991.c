//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netdb.h>

#define BUFFER_SIZE 4096

int main()
{
    int sockfd, clientfd, serverfd, newsockfd;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in client_addr, server_addr;
    struct stat stat_buf;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind to port 8080
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 10);

    // Client connection loop
    while (1)
    {
        // Accept connection
        clientfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (clientfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        // Get client file information
        char filename[256];
        recv(clientfd, filename, 256, 0);

        // Check if file exists
        if (stat(filename, &stat_buf) == 0)
        {
            // File exists, send file data
            FILE *file = fopen(filename, "r");
            read(file, buffer, BUFFER_SIZE);
            send(clientfd, buffer, BUFFER_SIZE, 0);
            fclose(file);
        }
        else
        {
            // File does not exist, send error message
            send(clientfd, "Error: file not found", 25, 0);
        }

        // Close client connection
        close(clientfd);
    }

    return 0;
}