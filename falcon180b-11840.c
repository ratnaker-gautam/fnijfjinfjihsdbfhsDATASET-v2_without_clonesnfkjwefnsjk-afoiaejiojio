//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: artistic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<sys/time.h>

#define PORT 8080
#define MAX 100

int main()
{
    int sockfd, newsockfd, len, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if(sockfd < 0)
    {
        perror("socket failed");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if(bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    while(1)
    {
        printf("Waiting for connection...\n");
        sd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        if(sd < 0)
        {
            perror("accept");
            exit(1);
        }

        printf("Connection established with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while(1)
        {
            bzero(buffer, sizeof(buffer));

            len = read(sd, buffer, sizeof(buffer));

            if(len < 0)
            {
                perror("read");
                exit(1);
            }

            if(len == 0)
            {
                printf("Connection closed\n");
                break;
            }

            printf("Received message: %s\n", buffer);

            send(sd, buffer, sizeof(buffer), 0);
        }

        close(sd);
    }

    close(sockfd);

    return 0;
}