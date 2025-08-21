//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientfd, port, listenfd, i, n, buflen, clientlen;
    char buffer[MAX_BUFFER_SIZE];
    struct sockaddr_in server_addr, client_addr;

    listenfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (listenfd == -1)
    {
        perror("Socket error");
        exit(1);
    }

    server_addr.sin_port = htons(8080);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(listenfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    while (1)
    {
        clientlen = sizeof(client_addr);
        clientfd = accept(listenfd, (struct sockaddr *)&client_addr, &clientlen);

        if (clientfd == -1)
        {
            perror("Accept error");
            continue;
        }

        buflen = read(clientfd, buffer, MAX_BUFFER_SIZE);

        if (buflen > 0)
        {
            write(clientfd, buffer, buflen);
        }

        close(clientfd);
    }

    return 0;
}