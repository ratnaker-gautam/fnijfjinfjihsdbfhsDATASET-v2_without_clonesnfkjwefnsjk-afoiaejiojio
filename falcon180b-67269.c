//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: shocked
/* 
Author: [Your Name]
Date: [Date]

This program demonstrates the use of sockets in C programming language. It creates a TCP/IP socket connection between a client and a server. The client sends a message to the server, which then sends a response back to the client.

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX 100

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno = 8888;
    unsigned int clilen;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf("socket failed");
        exit(EXIT_FAILURE);
    }

    printf("socket created\n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("bind failed");
        exit(EXIT_FAILURE);
    }

    printf("bind done\n");

    listen(sockfd, 5);

    printf("server is listening\n");

    clilen = sizeof(cli_addr);

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

    if (newsockfd < 0)
    {
        printf("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("connection established\n");

    while(1)
    {
        bzero(buffer, MAX);
        n = read(newsockfd, buffer, MAX);

        if (n < 0)
        {
            printf("read failed");
            exit(EXIT_FAILURE);
        }

        printf("message from client : %s\n", buffer);

        send(newsockfd, "server response", strlen("server response"), 0);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}