//Falcon2-11B DATASET v1.0 Category: Building a HTTP Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80

int main()
{
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[1000];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    strcpy(buffer, "GET / HTTP/1.1\r\nHost: www.google.com\r\n\r\n");

    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
    {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    if (recv(sockfd, buffer, 1000, 0) < 0)
    {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("%s", buffer);
    return 0;
}