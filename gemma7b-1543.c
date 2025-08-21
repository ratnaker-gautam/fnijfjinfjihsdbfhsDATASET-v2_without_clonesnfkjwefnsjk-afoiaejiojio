//Gemma-7B DATASET v1.0 Category: Chat server ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd, port, clilen;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(sockfd, &clilen);

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clilen);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

    while (1)
    {
        memset(buffer, 0, 1024);
        recv(newsockfd, buffer, 1024, 0);

        if (strcmp(buffer, "quit") == 0)
        {
            break;
        }

        printf("Client: %s\n", buffer);
        send(newsockfd, buffer, strlen(buffer) + 1, 0);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}