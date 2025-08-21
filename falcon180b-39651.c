//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    char sendbuf[MAX], recvbuf[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New connection with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(sendbuf, MAX);
            bzero(recvbuf, MAX);

            n = read(newsockfd, recvbuf, MAX);
            if (n < 0) {
                perror("read failed");
                exit(EXIT_FAILURE);
            }

            printf("Received message: %s\n", recvbuf);

            if (strcmp(recvbuf, "quit") == 0) {
                break;
            }

            send(newsockfd, sendbuf, strlen(sendbuf), 0);
        }

        close(newsockfd);
    }

    return 0;
}