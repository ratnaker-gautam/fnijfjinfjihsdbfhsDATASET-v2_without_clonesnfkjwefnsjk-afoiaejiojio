//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: artistic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errno.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

#define PORT 8080
#define MAX 100

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, addrlen, connfd, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if(sockfd == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    printf("\n Socket created \n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if(bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr))<0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    printf("\n bind done \n");

    if(listen(sockfd, 5) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("\n Listening \n");

    addrlen = sizeof(cli_addr);

    while(1)
    {
        connfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);

        if(connfd < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("\n Connection accepted \n");

        for(i=0;i<5;i++)
        {
            sd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);

            if(sd < 0)
            {
                perror("accept");
                exit(EXIT_FAILURE);
            }

            printf("\n %d clients connected \n", i+1);
        }

        close(sockfd);
        exit(0);
    }

    return 0;
}