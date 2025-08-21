//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, addrlen;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen1 = sizeof(serv_addr);
    int addrlen2 = sizeof(cli_addr);

    char *message = "PING REQUEST";
    char *recv_message = "PING RESPONSE";

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if(sockfd < 0)
    {
        printf("socket creation failed");
        exit(0);
    }

    if(setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)))
    {
        printf("setsockopt failed");
        exit(0);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if(bind(sockfd, (SA *)&serv_addr, addrlen1) < 0)
    {
        printf("bind failed");
        exit(0);
    }

    printf("waiting for connection....\n");

    addrlen = sizeof(cli_addr);

    newsockfd = accept(sockfd, (SA *)&cli_addr, &addrlen2);

    if(newsockfd < 0)
    {
        printf("client connection failed");
        exit(0);
    }

    send(newsockfd, message, strlen(message), 0);

    recv(newsockfd, buffer, MAX, 0);

    if(strcmp(buffer, recv_message) == 0)
    {
        printf("ping successful\n");
    }
    else
    {
        printf("ping failed\n");
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}