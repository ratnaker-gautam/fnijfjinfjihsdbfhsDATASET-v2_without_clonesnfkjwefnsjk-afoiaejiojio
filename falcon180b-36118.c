//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAXLINE 4096
#define TRUE 1
#define FALSE 0
#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    int maxfd;
    fd_set master_fds, read_fds;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int addrlen;
    char *message;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    FD_ZERO(&master_fds);
    FD_SET(sockfd, &master_fds);
    maxfd = sockfd;

    message = malloc(MAXLINE * sizeof(char));
    if (message == NULL) {
        perror("malloc");
        exit(1);
    }

    while (TRUE) {
        read_fds = master_fds;
        if (select(maxfd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(1);
        }

        for (int i = 0; i <= maxfd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == sockfd) {
                    addrlen = sizeof(client_addr);
                    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen);
                    if (newsockfd == -1) {
                        perror("accept");
                        exit(1);
                    }

                    FD_SET(newsockfd, &master_fds);
                    if (newsockfd > maxfd) {
                        maxfd = newsockfd;
                    }
                } else {
                    if (recv(i, message, MAXLINE, 0) == 0) {
                        close(i);
                        FD_CLR(i, &master_fds);
                    } else {
                        send(sockfd, message, strlen(message), 0);
                    }
                }
            }
        }
    }

    free(message);
    close(sockfd);
    return 0;
}