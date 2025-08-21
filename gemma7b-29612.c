//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define LISTEN_PORT 8080

int main()
{
    int sockfd, newsockfd, port, clientlen;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(LISTEN_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    while (1)
    {
        clientlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), client_addr.sin_port);

        memset(buffer, 0, 1024);
        read(newsockfd, buffer, 1024);
        printf("Received: %s\n", buffer);

        memset(buffer, 0, 1024);
        strcpy(buffer, "Hello, world!");
        write(newsockfd, buffer, strlen(buffer));

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}