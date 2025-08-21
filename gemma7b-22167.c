//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Socket error");
        exit(1);
    }

    // Bind to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Bind error");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Accept error");
        exit(1);
    }

    // Send and receive data
    printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);
    while (1)
    {
        // Receive data
        int nread = read(newsockfd, buffer, 1024);
        if (nread < 0)
        {
            perror("Read error");
            break;
        }

        // Print data
        printf("Received: %s\n", buffer);

        // Send data
        int nwrite = write(newsockfd, buffer, nread);
        if (nwrite < 0)
        {
            perror("Write error");
            break;
        }

        // Check for end-of-file
        if (strcmp(buffer, "end") == 0)
        {
            break;
        }
    }

    // Close connection
    close(newsockfd);
    close(sockfd);

    return 0;
}