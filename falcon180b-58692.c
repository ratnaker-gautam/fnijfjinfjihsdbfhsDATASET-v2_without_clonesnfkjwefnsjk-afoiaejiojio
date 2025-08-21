//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX 80
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno, n, c, len;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    char ip[16];
    int opt = 1;
    int addrlen = sizeof(cli_addr);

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

    listen(sockfd, 5);
    while(1)
    {
        printf("\nWaiting for connection...\n");
        newsockfd = accept(sockfd, (SA *)&cli_addr, &addrlen);
        if (newsockfd < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        inet_ntop(AF_INET, &cli_addr.sin_addr, ip, 16);
        printf("\nConnection from %s on port %d\n", ip, ntohs(cli_addr.sin_port));

        while(1)
        {
            bzero(buffer, MAX);
            n = read(newsockfd, buffer, MAX);
            if (n < 0)
            {
                perror("read");
                exit(EXIT_FAILURE);
            }
            buffer[n] = '\0';
            printf("\n%s", buffer);

            if(strcmp(buffer, "bye") == 0)
            {
                printf("\nClosing connection...\n");
                close(newsockfd);
                break;
            }

            len = strlen(buffer);
            send(newsockfd, buffer, len, 0);
        }
    }
    return 0;
}