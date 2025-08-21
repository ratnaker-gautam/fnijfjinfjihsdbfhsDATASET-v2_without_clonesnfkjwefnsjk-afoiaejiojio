//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>

#define MAX 80
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno, clilen, ret;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);

    clilen = sizeof(cli_addr);

    while (1)
    {
        puts("Waiting for client to connect...");

        newsockfd = accept(sockfd, (SA *)&cli_addr, &clilen);

        if (newsockfd < 0)
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Client connected with IP address: %s and port: %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1)
        {
            bzero(buffer, MAX);

            ret = recv(newsockfd, buffer, MAX, 0);

            if (ret < 0)
            {
                perror("recv failed");
                exit(EXIT_FAILURE);
            }

            printf("Message received from client: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0)
            {
                break;
            }

            send(newsockfd, buffer, strlen(buffer), 0);
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}