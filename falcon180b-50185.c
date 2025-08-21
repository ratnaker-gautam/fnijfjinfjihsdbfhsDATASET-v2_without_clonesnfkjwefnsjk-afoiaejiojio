//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[BUFFER_SIZE];
    char *hostname = "127.0.0.1";
    int i, maxfd, connfd, addrlen;
    fd_set readfds;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 1234;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    FD_ZERO(&readfds);

    FD_SET(sockfd, &readfds);
    maxfd = sockfd;

    while (1) {
        FD_SET(0, &readfds);
        addrlen = sizeof(cli_addr);

        select(maxfd + 1, &readfds, NULL, NULL, NULL);

        if (FD_ISSET(sockfd, &readfds)) {
            connfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
            if (connfd < 0) {
                perror("accept");
                exit(EXIT_FAILURE);
            }

            FD_SET(connfd, &readfds);
            if (connfd > maxfd) {
                maxfd = connfd;
            }
        }

        for (i = 0; i <= maxfd; i++) {
            if (FD_ISSET(i, &readfds)) {
                if (i == sockfd) {
                    connfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
                    if (connfd < 0) {
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }

                    FD_SET(connfd, &readfds);
                    if (connfd > maxfd) {
                        maxfd = connfd;
                    }
                } else if (i > 0) {
                    if ((newsockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
                        perror("socket failed");
                        exit(EXIT_FAILURE);
                    }

                    if (connect(newsockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr)) < 0) {
                        perror("connect failed");
                        exit(EXIT_FAILURE);
                    }

                    FD_SET(newsockfd, &readfds);
                    if (newsockfd > maxfd) {
                        maxfd = newsockfd;
                    }
                }

                if (FD_ISSET(i, &readfds)) {
                    if ((recv(i, buffer, BUFFER_SIZE, 0)) <= 0) {
                        close(i);
                        FD_CLR(i, &readfds);
                    } else {
                        send(i, buffer, strlen(buffer), 0);
                    }
                }
            }
        }
    }

    return 0;
}