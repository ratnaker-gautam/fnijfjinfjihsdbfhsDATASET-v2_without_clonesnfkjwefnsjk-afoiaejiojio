//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main() {
    int sockfd, newsockfd, portno, clilen, recv_len;
    char buffer[1024];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(SERVER_PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        send(newsockfd, "Welcome to Internet Speed Test Application\r\n", strlen("Welcome to Internet Speed Test Application\r\n"), 0);

        while (1) {
            memset(buffer, 0, sizeof(buffer));

            recv_len = recv(newsockfd, buffer, sizeof(buffer), 0);

            if (recv_len < 0) {
                perror("recv failed");
                exit(EXIT_FAILURE);
            }

            if (recv_len == 0) {
                break;
            }

            printf("Received: %s", buffer);
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}