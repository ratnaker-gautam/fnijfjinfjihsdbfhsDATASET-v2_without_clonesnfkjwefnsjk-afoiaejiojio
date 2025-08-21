//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        printf("waiting for connection...\n");
        newsockfd = accept(sockfd, (SA *)&cli_addr, sizeof(cli_addr));

        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("connection established with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, MAX);
            n = read(newsockfd, buffer, MAX);

            if (n < 0) {
                perror("read failed");
                exit(EXIT_FAILURE);
            }

            if (n == 0) {
                printf("client disconnected\n");
                close(newsockfd);
                break;
            }

            printf("message received: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                printf("client requested exit\n");
                close(newsockfd);
                break;
            }

            send(newsockfd, buffer, strlen(buffer), 0);
        }
    }

    close(sockfd);
    return 0;
}