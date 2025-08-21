//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFSIZE 1024

int main()
{
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char recv_buf[BUFSIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    printf("Connected to server\n");

    while (1)
    {
        n = recv(sockfd, recv_buf, BUFSIZE, 0);

        if (n < 0)
        {
            perror("Error reading from server");
            exit(1);
        }

        printf("%s\n", recv_buf);
    }

    close(sockfd);

    return 0;
}