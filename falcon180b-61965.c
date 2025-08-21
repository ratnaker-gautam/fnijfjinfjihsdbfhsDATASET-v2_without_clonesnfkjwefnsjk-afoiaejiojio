//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX 100

int main()
{
    int sockfd, newsockfd, portno, clilen, i, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    char *message = "Welcome to the server!";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

        if (newsockfd < 0)
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        sd = fork();

        if (sd == 0)
        {
            close(sockfd);

            while (1)
            {
                bzero(buffer, MAX);
                recv(newsockfd, buffer, MAX, 0);

                if (strcmp(buffer, "exit") == 0)
                {
                    send(newsockfd, message, strlen(message), 0);
                    close(newsockfd);
                    exit(EXIT_SUCCESS);
                }

                send(newsockfd, message, strlen(message), 0);
            }
        }
        else
        {
            close(newsockfd);
        }
    }

    return 0;
}