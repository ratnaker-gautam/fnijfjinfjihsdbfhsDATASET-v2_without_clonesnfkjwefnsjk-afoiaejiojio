//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS];
    char msg[256], username[256];
    int i, n, clients = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    bind(sockfd, NULL, 0);

    while (clients < MAX_CLIENTS)
    {
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        clients++;
        clientfd[clients - 1] = newsockfd;

        printf("Client %d connected: %s\n", clients, username);

        // Exchange messages between client and server
        while (1)
        {
            n = read(clientfd[clients - 1], msg, 256);
            if (n > 0)
            {
                printf("Client %d: %s\n", clients, msg);
                write(clientfd[clients - 1], msg, n);
            }
            else if (n == 0)
            {
                printf("Client %d disconnected\n", clients);
                close(clientfd[clients - 1]);
                clients--;
                break;
            }
            else
            {
                perror("Error reading/writing");
                break;
            }
        }
    }

    close(sockfd);
    return 0;
}