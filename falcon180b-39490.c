//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, clilen, client_socket;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1025];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket failed");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons( PORT );

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    puts("Server is listening...");

    while(TRUE)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
        {
            perror("accept");
            exit(1);
        }

        puts("New connection");

        while(TRUE)
        {
            bzero(buffer, 1025);
            n = read(newsockfd, buffer, 1024);

            if (n < 0)
            {
                perror("read");
                exit(1);
            }

            if (n == 0)
            {
                puts("Client disconnected");
                close(newsockfd);
                break;
            }

            buffer[n] = '\0';
            printf("Received message : %s\n", buffer);

            send(newsockfd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}