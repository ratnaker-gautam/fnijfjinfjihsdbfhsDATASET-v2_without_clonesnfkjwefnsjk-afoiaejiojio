//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: detailed
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Socket error");
        return 1;
    }

    // Binding
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Bind error");
        return 1;
    }

    // Listening
    listen(sockfd, &clientlen);

    // Client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, (int *) &clientlen);
    if (newsockfd < 0)
    {
        perror("Accept error");
        return 1;
    }

    // Client communication
    char buffer[1024];
    recv(newsockfd, buffer, 1024, 0);
    printf("Client: %s\n", buffer);
    send(newsockfd, "Hello, client!", 13, 0);

    // Closing
    close(newsockfd);
    close(sockfd);

    return 0;
}