//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXLINE 1024

int main()
{
    int listenfd, connfd;
    struct sockaddr_in servaddr;
    char buff[MAXLINE];

    // Create a TCP socket
    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket");
        exit(1);
    }

    // Set the socket address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(1234);

    // Bind the socket to the address
    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listenfd, 10) < 0)
    {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    while (1)
    {
        if ((connfd = accept(listenfd, (struct sockaddr *)NULL, NULL)) < 0)
        {
            perror("accept");
            exit(1);
        }

        // Read the data from the client
        int n;
        while ((n = read(connfd, buff, MAXLINE)) > 0)
        {
            // Write the data back to the client
            write(connfd, buff, n);
        }

        // Close the connection
        close(connfd);
    }

    return 0;
}