//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT "8080"
#define MAX 1024

void error(char *msg)
{
    perror(msg);
    exit(0);
}

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, clilen, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("Socket failed");

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(atoi(PORT));

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("Bind failed");

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
            error("Accept failed");
        else
        {
            printf("New connection\n");
            fflush(stdout);

            char host[NI_MAXHOST];
            char service[NI_MAXSERV];

            if (getnameinfo((struct sockaddr *)&cli_addr, sizeof(cli_addr), host, NI_MAXHOST, service, NI_MAXSERV, 0) == 0)
            {
                printf("Connected with %s:%s\n", host, service);
            }
            else
            {
                inet_ntop(AF_INET, &cli_addr.sin_addr, host, NI_MAXHOST);
                printf("Connected with %s:%d\n", host, ntohs(cli_addr.sin_port));
            }

            send(newsockfd, "Welcome to the post-apocalyptic world!\n", strlen("Welcome to the post-apocalyptic world!\n"), 0);

            while ((len = recv(newsockfd, buffer, MAX, 0)) > 0)
            {
                buffer[len] = '\0';
                printf("Received message: %s\n", buffer);
                fflush(stdout);
            }

            close(newsockfd);
        }
    }

    return 0;
}