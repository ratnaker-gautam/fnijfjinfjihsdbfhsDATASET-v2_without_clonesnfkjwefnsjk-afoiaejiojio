//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_sockaddr, client_sockaddr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_sockaddr.sin_family = AF_INET;
    server_sockaddr.sin_port = htons(PORT);
    server_sockaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_sockaddr, sizeof(server_sockaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_sockaddr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        printf("Client connected: %s:%d\n", client_sockaddr.sin_addr.s_addr, client_sockaddr.sin_port);

        memset(buffer, 0, 1024);
        read(newsockfd, buffer, 1024);
        printf("Received: %s\n", buffer);

        memset(buffer, 0, 1024);
        strcpy(buffer, "Hello, world!");
        write(newsockfd, buffer, strlen(buffer));

        close(newsockfd);
    }

    return 0;
}