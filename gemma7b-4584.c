//Gemma-7B DATASET v1.0 Category: Chat server ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(65535);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    printf("C Chat Server is listening...\n");

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

        // Communicate with client
        while (1)
        {
            // Receive message from client
            int recv_len = recv(newsockfd, buffer, 1024, 0);
            if (recv_len < 0)
            {
                perror("Error receiving message");
                break;
            }

            // Send message to client
            printf("Client: %s\n", buffer);
            write(newsockfd, buffer, recv_len);

            // Check if client has disconnected
            if (strcmp(buffer, "quit") == 0)
            {
                break;
            }
        }

        close(newsockfd);
        printf("Client disconnected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);
    }

    close(sockfd);

    return 0;
}