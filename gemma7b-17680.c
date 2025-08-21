//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind socket to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 10);

    // Accept connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send and receive data
    while (1)
    {
        // Receive data
        int num_bytes = recv(newsockfd, buffer, 1024, 0);
        if (num_bytes < 0)
        {
            perror("Error receiving data");
            break;
        }

        // Check if client has sent end-of-message signal
        if (strcmp(buffer, "end") == 0)
        {
            break;
        }

        // Send data back to client
        send(newsockfd, buffer, num_bytes, 0);
    }

    // Close connections
    close(newsockfd);
    close(sockfd);

    return 0;
}