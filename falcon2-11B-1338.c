//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sockfd, n, portno, addrlen;
    struct sockaddr_in serv_addr;

    if ( ( sockfd = socket(AF_INET, SOCK_STREAM, 0) ) < 0 )
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 50000;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(portno);

    if ( connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0 )
    {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Pinging 127.0.0.1: \n");
    for (;;)
    {
        if ( send(sockfd, "Hello, world!\n", 20, 0) < 0 )
        {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        n = recv(sockfd, &n, 1, 0);
        if (n < 0)
        {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        if (n == 0)
            break;

        printf("Received %d bytes from 127.0.0.1\n", n);
    }

    printf("Ping completed\n");

    close(sockfd);
    return 0;
}