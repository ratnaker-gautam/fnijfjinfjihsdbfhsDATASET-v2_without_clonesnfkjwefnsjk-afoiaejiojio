//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

int main()
{
    int sockfd, newsockfd, clientfd, port, i, flag = 0;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in sock_addr, client_addr;

    port = 8080;
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = htons(port);
    sock_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr));

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd == -1)
    {
        perror("Error accepting connection");
        exit(1);
    }

    clientfd = accept(newsockfd, (struct sockaddr *)&client_addr, NULL);
    if (clientfd == -1)
    {
        perror("Error accepting connection");
        exit(1);
    }

    flag = 1;
    while (flag)
    {
        memset(buffer, 0, BUFFER_SIZE);
        read(clientfd, buffer, BUFFER_SIZE);

        if (strcmp(buffer, "END") == 0)
        {
            flag = 0;
        }

        printf("Client: %s\n", buffer);

        memset(buffer, 0, BUFFER_SIZE);
        printf("Proxy: ");
        fgets(buffer, BUFFER_SIZE, stdin);

        write(clientfd, buffer, strlen(buffer) + 1);
    }

    close(clientfd);
    close(newsockfd);
    close(sockfd);

    return 0;
}