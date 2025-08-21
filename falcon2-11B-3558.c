//Falcon2-11B DATASET v1.0 Category: Cat Language Translator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int sockfd, new_connfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int n;

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1)
    {
        if ((new_connfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &n)) < 0)
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connected with %s\n", inet_ntoa(cli_addr.sin_addr));

        while (1)
        {
            n = read(new_connfd, buffer, sizeof(buffer));
            if (n <= 0)
                break;
            write(new_connfd, buffer, n);
        }

        close(new_connfd);
    }

    close(sockfd);
    return 0;
}