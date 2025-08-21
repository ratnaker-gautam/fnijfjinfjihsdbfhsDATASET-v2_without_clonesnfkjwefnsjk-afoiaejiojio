//Falcon-180B DATASET v1.0 Category: Networking ; Style: shocked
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

#define MAXLINE 1024

int main() {
    int sockfd;
    struct sockaddr_in serveraddr;
    char buffer[MAXLINE];
    int addrlen;
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    addrlen = sizeof(serveraddr);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, addrlen) == -1) {
        perror("connect");
        exit(1);
    }

    while (1) {
        memset(buffer, 0, MAXLINE);
        n = read(sockfd, buffer, MAXLINE);
        if (n == 0) {
            printf("Server closed connection\n");
            break;
        }
        printf("Received message: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}