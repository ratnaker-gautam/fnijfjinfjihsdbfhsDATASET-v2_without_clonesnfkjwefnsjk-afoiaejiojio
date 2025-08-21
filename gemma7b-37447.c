//Gemma-7B DATASET v1.0 Category: Chat server ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, clientfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int clients[MAX_CLIENTS] = {0};
    int client_count = 0;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Bind to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    // Listen for clients
    while (1)
    {
        clientfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (clientfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        // Add client to list
        clients[client_count++] = clientfd;

        // Send welcome message
        write(clientfd, "Welcome to the chat server!", 34);

        // Listen for client messages
        while (1)
        {
            int len = read(clientfd, buffer, 1024);
            if (len > 0)
            {
                // Broadcast message to other clients
                for (int i = 0; i < client_count; i++)
                {
                    if (clients[i] != clientfd)
                    {
                        write(clients[i], buffer, len);
                    }
                }
            }
            else
            {
                close(clientfd);
                break;
            }
        }

        // Remove client from list
        clients[client_count--] = 0;
    }

    return 0;
}