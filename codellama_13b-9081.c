//Code Llama-13B DATASET v1.0 Category: Building a FTP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 21
#define MAXDATASIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serveraddr;
    char buffer[MAXDATASIZE];

    if (argc != 2) {
        fprintf(stderr, "usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &serveraddr.sin_addr) <= 0) {
        fprintf(stderr, "inet_pton error for %s\n", argv[1]);
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        perror("connect");
        exit(1);
    }

    send(sockfd, "USER anonymous\r\n", strlen("USER anonymous\r\n"), 0);
    send(sockfd, "PASS anonymous@\r\n", strlen("PASS anonymous@\r\n"), 0);
    send(sockfd, "PWD\r\n", strlen("PWD\r\n"), 0);

    n = recv(sockfd, buffer, MAXDATASIZE, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }
    printf("%s\n", buffer);

    close(sockfd);

    return 0;
}