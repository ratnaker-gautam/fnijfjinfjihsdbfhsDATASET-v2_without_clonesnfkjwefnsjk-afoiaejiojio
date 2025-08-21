//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

int main()
{
    int sockfd;
    char buffer[MAXLINE];
    char *hello = "Hello from server";
    struct sockaddr_in servaddr, cliaddr;

    // Creating socket file descriptor
    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 )
    {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));

    // Filling server information
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Binding the socket with the server address
    if ( bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0 )
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for client connections
    if ( listen(sockfd, 5) < 0 )
    {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    int len, n;
    while (1)
    {
        len = sizeof(cliaddr);

        // Accepting client connection
        int connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
        if ( connfd < 0 )
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Client connected from: %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        // Reading data from the client
        n = read(connfd, buffer, MAXLINE);
        if ( n < 0 )
        {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        buffer[n] = '\0';
        printf("Client sent: %s\n", buffer);

        // Writing data to the client
        n = write(connfd, hello, strlen(hello));
        if ( n < 0 )
        {
            perror("write failed");
            exit(EXIT_FAILURE);
        }

        // Closing client connection
        close(connfd);
    }

    // Closing server socket
    close(sockfd);

    return 0;
}