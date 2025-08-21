//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, clientfd, numclients = 0, buflen = 256;
    char buf[buflen], client_name[256];
    struct sockaddr_in server_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(65535);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("Error binding socket");
        exit(1);
    }

    listen(sockfd, MAX_CLIENTS);

    while (1)
    {
        clientfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (clientfd == -1)
        {
            perror("Error accepting client");
            continue;
        }

        numclients++;

        sprintf(client_name, "Client %d", numclients);

        memset(buf, 0, buflen);

        printf("Client %s connected.\n", client_name);

        while (strcmp(buf, "quit") != 0)
        {
            recv(clientfd, buf, buflen, 0);
            printf("Client %s: %s\n", client_name, buf);
            memset(buf, 0, buflen);
            send(clientfd, buf, buflen, 0);
        }

        close(clientfd);
        printf("Client %s disconnected.\n", client_name);
    }

    return 0;
}