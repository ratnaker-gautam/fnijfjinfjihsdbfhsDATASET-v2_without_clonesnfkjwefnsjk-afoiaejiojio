//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main(int argc, char *argv[])
{
    int listenfd, connfd;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(serv_addr);
    char buffer[1024];
    int n;

    // Create a TCP/IP socket
    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0)
    {
        perror("socket");
        exit(1);
    }

    // Set up the server's address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8888);

    // Allow the server to be accessible by everyone
    if (bind(listenfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind");
        exit(1);
    }

    // Allow the server to listen for multiple connections
    if (listen(listenfd, 3) < 0)
    {
        perror("listen");
        exit(1);
    }

    while (1)
    {
        // Accept a connection, blocking until one occurs
        connfd = accept(listenfd, (struct sockaddr *) &cli_addr, (socklen_t *) &addrlen);
        if (connfd < 0)
        {
            perror("accept");
            exit(1);
        }

        printf("New connection\n");

        // Receive a message from the client
        memset(buffer, 0, sizeof(buffer));
        n = recv(connfd, buffer, sizeof(buffer), 0);
        if (n < 0)
        {
            perror("recv");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        // Send a message to the client
        memset(buffer, 0, sizeof(buffer));
        strcat(buffer, "Hello, World!");
        n = send(connfd, buffer, sizeof(buffer), 0);
        if (n < 0)
        {
            perror("send");
            exit(1);
        }

        // Close the connection
        close(connfd);
    }

    return 0;
}