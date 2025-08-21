//Falcon-180B DATASET v1.0 Category: Networking ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUF_SIZE 1024
#define PORT 8080
#define SERVER_IP "127.0.0.1"

int main()
{
    int sockfd, connfd, addrlen;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[BUF_SIZE];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        printf("Socket creation failed.\n");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(SERVER_IP);
    servaddr.sin_port = htons(PORT);

    // Bind socket to server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
    {
        printf("Bind failed.\n");
        exit(EXIT_FAILURE);
    }

    // Listen on socket
    if (listen(sockfd, 5) == -1)
    {
        printf("Listen failed.\n");
        exit(EXIT_FAILURE);
    }

    while (1)
    {
        // Accept a connection
        addrlen = sizeof(cliaddr);
        connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &addrlen);
        if (connfd == -1)
        {
            printf("Accept failed.\n");
            exit(EXIT_FAILURE);
        }

        // Receive data from client
        n = recv(connfd, buffer, BUF_SIZE, 0);
        if (n <= 0)
        {
            printf("Recv failed.\n");
            exit(EXIT_FAILURE);
        }

        // Send data to client
        send(connfd, buffer, n, 0);

        // Close connection
        close(connfd);
    }

    return 0;
}