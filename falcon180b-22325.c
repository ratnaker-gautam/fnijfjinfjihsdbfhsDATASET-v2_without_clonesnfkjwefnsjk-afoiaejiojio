//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX 1024
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int n;
    char *message;
    message = "Welcome to the server!";
    puts(message);

    if( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons( PORT );

    if( bind(sockfd, (SA*)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(1);
    }

    if( listen(sockfd, 5) < 0)
    {
        perror("listen");
        exit(1);
    }

    while(1)
    {
        addrlen = sizeof(cli_addr);
        if( (newsockfd = accept(sockfd, (SA*)&cli_addr, (socklen_t*)&addrlen)) < 0)
        {
            perror("accept");
            exit(1);
        }
        puts("New connection");
        send(newsockfd, message, strlen(message), 0);
        close(newsockfd);
    }
    return 0;
}