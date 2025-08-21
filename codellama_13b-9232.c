//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: imaginative
/*
 * Imaginary C Network Ping Test
 *
 * This program is a unique example of a network ping test program,
 * written in an imaginative style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sockfd, n;
    char recvline[1024], sendline[1024];
    struct sockaddr_in serveraddr;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname/IP address>\n", argv[0]);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(80);

    if (inet_pton(AF_INET, argv[1], &serveraddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("connect");
        exit(1);
    }

    while (fgets(sendline, sizeof(sendline), stdin) != NULL) {
        if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
            perror("send");
            exit(1);
        }

        if ((n = recv(sockfd, recvline, sizeof(recvline), 0)) < 0) {
            perror("recv");
            exit(1);
        }

        printf("Received %d bytes: %s\n", n, recvline);
    }

    close(sockfd);

    return 0;
}