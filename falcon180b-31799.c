//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define PORT 8080
#define MAX 100

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int maxfd;
    fd_set readfds;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);
    maxfd = sockfd;

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(sockfd, &readfds);
        maxfd = sockfd;

        for (int i = 0; i < maxfd; i++) {
            if (FD_ISSET(i, &readfds)) {
                if (i == sockfd) {
                    clientlen = sizeof(cli_addr);
                    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&clientlen);
                    if (newsockfd < 0) {
                        perror("accept");
                    } else {
                        FD_SET(newsockfd, &readfds);
                        if (newsockfd > maxfd)
                            maxfd = newsockfd;
                        printf("New connection, socket fd is %d\n", newsockfd);
                    }
                } else {
                    memset(buffer, 0, MAX);
                    if (recv(i, buffer, MAX, 0) < 0) {
                        perror("recv");
                        close(i);
                        FD_CLR(i, &readfds);
                    } else {
                        printf("Received message: %s\n", buffer);
                    }
                }
            }
        }
    }

    return 0;
}