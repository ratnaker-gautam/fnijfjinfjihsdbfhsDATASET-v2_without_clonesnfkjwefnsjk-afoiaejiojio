//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: shocked
#include <stdio.h>
#include <netdb.h>
#include <stdlib.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int client_fd[MAX_CLIENTS] = { -1 };
    int num_clients = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    listen(sockfd, MAX_CLIENTS);

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        client_fd[num_clients] = newsockfd;
        num_clients++;

        printf("Client connected: %d\n", num_clients);

        memset(buffer, 0, 1024);

        while (recv(client_fd[num_clients - 1], buffer, 1024, 0) > 0)
        {
            printf("Client: %s\n", buffer);
            send(client_fd[num_clients - 1], buffer, strlen(buffer) + 1, 0);
        }

        close(client_fd[num_clients - 1]);
        client_fd[num_clients - 1] = -1;
        num_clients--;

        printf("Client disconnected: %d\n", num_clients);
    }

    return 0;
}