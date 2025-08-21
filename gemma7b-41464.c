//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int client_fd[MAX_CLIENTS] = { -1 };
    int clients = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        client_fd[clients] = newsockfd;
        clients++;

        if (clients == MAX_CLIENTS)
        {
            for (int i = 0; i < clients; i++)
            {
                close(client_fd[i]);
            }
            clients = 0;
        }

        memset(buffer, 0, 1024);
        read(newsockfd, buffer, 1024);
        printf("Client: %s - Message: %s\n", cli_addr.sin_addr.s_addr, buffer);

        write(newsockfd, buffer, 1024);
        close(newsockfd);
    }

    return 0;
}