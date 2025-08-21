//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX 100

int main()
{
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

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

        for (i = 0; i < 5; i++)
        {
            if (i!= newsockfd)
            {
                close(i);
            }
        }

        printf("Connection with client established\n");

        while (1)
        {
            bzero(buffer, MAX);
            sd = read(newsockfd, buffer, MAX);

            if (sd < 0)
            {
                perror("read failed");
                exit(EXIT_FAILURE);
            }

            printf("Received string is: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0)
            {
                break;
            }

            valread = write(newsockfd, buffer, strlen(buffer));

            if (valread <= 0)
            {
                perror("write failed");
                exit(EXIT_FAILURE);
            }
        }

        close(newsockfd);
    }

    return 0;
}