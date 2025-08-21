//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: high level of detail
#include <stdio.h>
#include <netdb.h>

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
        perror("Error creating socket");
        return 1;
    }

    // Binding server to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    // Listening for client connections
    listen(sockfd, 10);

    // Client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return 1;
    }

    // Data transfer
    printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);
    memset(buffer, 0, 1024);
    read(newsockfd, buffer, 1024);
    printf("Client message: %s\n", buffer);
    write(newsockfd, buffer, 1024);

    // Closing connections
    close(newsockfd);
    close(sockfd);

    return 0;
}