//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    int sockfd, newsockfd, portno, clilen, ret;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1025];
    int maxfd, clientfd, max_clientfd;
    fd_set master_fds, read_fds;
    struct timeval timeout;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(5000);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    FD_ZERO(&master_fds);
    FD_SET(sockfd, &master_fds);
    maxfd = sockfd;

    while (1) {
        read_fds = master_fds;
        timeout.tv_sec = 10;
        timeout.tv_usec = 0;

        ret = select(maxfd + 1, &read_fds, NULL, NULL, &timeout);

        if (ret == 0)
            continue;

        if (FD_ISSET(sockfd, &read_fds)) {
            clilen = sizeof(cli_addr);
            newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

            printf("New client connected on socket %d\n", newsockfd);
            FD_SET(newsockfd, &master_fds);
            if (newsockfd > maxfd)
                maxfd = newsockfd;
        }

        for (clientfd = 0; clientfd <= maxfd; clientfd++) {
            if (FD_ISSET(clientfd, &read_fds)) {
                memset(buffer, 0, sizeof(buffer));
                ret = recv(clientfd, buffer, sizeof(buffer), 0);

                if (ret <= 0) {
                    printf("Client disconnected on socket %d\n", clientfd);
                    close(clientfd);
                    FD_CLR(clientfd, &master_fds);
                } else {
                    printf("Received message: %s\n", buffer);
                    send(clientfd, buffer, strlen(buffer), 0);
                }
            }
        }
    }

    return 0;
}