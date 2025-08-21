//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX 1024
#define PORT 8080

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, addrlen, clientlen, val = 1;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    if(argc < 2)
    {
        printf("Enter the IP address and port number\n");
        return 0;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if(sockfd < 0)
    {
        printf("Error in socket creation\n");
        exit(0);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(PORT);

    if(bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error in binding\n");
        exit(0);
    }

    if(listen(sockfd, 5) < 0)
    {
        printf("Error in listening\n");
        exit(0);
    }

    addrlen = sizeof(cli_addr);

    while(1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);

        if(newsockfd < 0)
        {
            printf("Error in accept\n");
            exit(0);
        }

        printf("Connection established with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while(1)
        {
            bzero(buffer, MAX);

            if(recv(newsockfd, buffer, MAX, 0) <= 0)
            {
                printf("Connection closed by client\n");
                close(newsockfd);
                exit(0);
            }

            printf("Received message : %s\n", buffer);

            if(send(newsockfd, buffer, strlen(buffer), 0) < 0)
            {
                printf("Error in sending message\n");
                exit(0);
            }
        }
    }

    close(sockfd);
    return 0;
}