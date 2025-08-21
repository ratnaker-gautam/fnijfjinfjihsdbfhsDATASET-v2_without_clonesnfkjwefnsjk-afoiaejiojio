//Gemma-7B DATASET v1.0 Category: Firewall ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>

#define SERVER_PORT 8888

int main()
{
    int sockfd, newsockfd, clientlen, flag = 0;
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

    while (1)
    {
        clientlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            exit(1);
        }

        char buffer[1024];
        memset(buffer, 0, 1024);

        read(newsockfd, buffer, 1024);

        if (strcmp(buffer, "HELLO") == 0)
        {
            flag = 1;
            write(newsockfd, "WELCOME", 8);
        }

        close(newsockfd);
    }

    if (flag)
    {
        printf("Client connected!\n");
    }

    return 0;
}