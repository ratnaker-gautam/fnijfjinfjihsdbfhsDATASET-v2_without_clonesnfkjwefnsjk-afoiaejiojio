//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[])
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

    bzero((char *)&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1)
    {
        puts("Waiting for connections...");

        newsockfd = accept(sockfd, (SA *)&cli_addr, &clilen);

        if (newsockfd < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection with client established\n");

        while (1)
        {
            bzero(buffer, MAX);

            printf("Enter the string: ");
            fgets(buffer, MAX, stdin);

            send(newsockfd, buffer, strlen(buffer), 0);

            bzero(buffer, MAX);

            valread = read(newsockfd, buffer, MAX);

            if (valread < 0)
            {
                perror("read");
                exit(EXIT_FAILURE);
            }

            printf("String received from client: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0)
            {
                break;
            }
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}