//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Cyberpunk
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

#define BUF_SIZE 1024

int main() {
    int sockfd, newsockfd, portno, clilen, i, sd, val;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    fd_set readfds;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);

    while (1) {
        sd = select(sockfd + 1, &readfds, NULL, NULL, NULL);

        if (sd == -1) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        if (FD_ISSET(sockfd, &readfds)) {
            newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

            if (newsockfd < 0) {
                perror("accept");
                exit(EXIT_FAILURE);
            }

            printf("New connection\n");

            FD_SET(newsockfd, &readfds);
        }

        for (i = 0; i <= sockfd; i++) {
            if (FD_ISSET(i, &readfds)) {
                if (i == sockfd) {
                    printf("Waiting for connection...\n");
                } else {
                    memset(buffer, 0, BUF_SIZE);

                    if ((val = read(i, buffer, BUF_SIZE)) == 0) {
                        close(i);
                        FD_CLR(i, &readfds);
                        printf("Connection closed\n");
                    } else {
                        buffer[val] = '\0';
                        printf("Received message: %s", buffer);
                    }
                }
            }
        }
    }

    return 0;
}