//Gemma-7B DATASET v1.0 Category: Chat server ; Style: retro
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 5

char buffer[1024];

int main()
{
    int sockfd, newsockfd, clients[MAX_CLIENTS], i, j, port = 8080;
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for clients
    for (i = 0; i < MAX_CLIENTS; i++)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        clients[i] = newsockfd;
    }

    // Chat loop
    for (j = 0; j < MAX_CLIENTS; j++)
    {
        // Receive message from client
        recv(clients[j], buffer, 1024, 0);

        // Broadcast message to other clients
        for (i = 0; i < MAX_CLIENTS; i++)
        {
            if (clients[i] != clients[j])
            {
                send(clients[i], buffer, 1024, 0);
            }
        }
    }

    // Close connections
    for (i = 0; i < MAX_CLIENTS; i++)
    {
        close(clients[i]);
    }

    return 0;
}