//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LINE 4096

int main()
{
    int sockfd, portno, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LINE];
    char line[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(sockfd, 5) < 0)
    {
        perror("ERROR on listen");
        exit(1);
    }

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &n);
        if (newsockfd < 0)
        {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connection from %s port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
        bzero(buffer, MAX_LINE);

        while ((n = read(newsockfd, buffer, MAX_LINE)) > 0)
        {
            printf("Received %d bytes from client\n", n);
            printf("%.*s", n, buffer);

            n = write(newsockfd, buffer, n);
            if (n < 0)
            {
                perror("ERROR writing to socket");
                exit(1);
            }

            bzero(buffer, MAX_LINE);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}