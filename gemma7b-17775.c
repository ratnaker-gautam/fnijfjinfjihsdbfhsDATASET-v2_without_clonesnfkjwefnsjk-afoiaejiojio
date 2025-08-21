//Gemma-7B DATASET v1.0 Category: Chat server ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, clientfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8888);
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

        printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

        // Receive message from client
        recv(clientfd, buffer, 1024, 0);
        printf("Client message: %s\n", buffer);

        // Send message to client
        sprintf(buffer, "Server message: Hello, %s!", client_addr.sin_addr.s_addr);
        send(clientfd, buffer, strlen(buffer), 0);

        close(clientfd);
    }

    return 0;
}