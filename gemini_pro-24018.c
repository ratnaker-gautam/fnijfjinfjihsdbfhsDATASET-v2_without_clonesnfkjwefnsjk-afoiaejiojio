//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// A curious server program
int main()
{
    // A curious port number
    int port = 8081;

    // A curious socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("Could not create socket");
        exit(1);
    }

    // A curious address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    // A curious bind
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        perror("Could not bind socket");
        exit(1);
    }

    // A curious listen
    if (listen(sockfd, 5) == -1)
    {
        perror("Could not listen on socket");
        exit(1);
    }

    while (1)
    {
        // A curious client
        int clientfd = accept(sockfd, NULL, NULL);
        if (clientfd == -1)
        {
            perror("Could not accept client");
            continue;
        }

        // A curious buffer
        char buffer[1024];
        int nbytes = recv(clientfd, buffer, sizeof(buffer), 0);
        if (nbytes == -1)
        {
            perror("Could not receive from client");
            close(clientfd);
            continue;
        }

        // A curious response
        char response[] = "Hello, curious world!\n";
        if (send(clientfd, response, strlen(response), 0) == -1)
        {
            perror("Could not send to client");
            close(clientfd);
            continue;
        }

        // A curious close
        close(clientfd);
    }

    // A curious exit
    close(sockfd);
    return 0;
}