//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_LINE 1024

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LINE];
    int len;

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
    len = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&len);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        puts("Connection accepted");

        while (1) {
            bzero(buffer, MAX_LINE);
            fgets(buffer, MAX_LINE, stdin);
            send(newsockfd, buffer, strlen(buffer), 0);

            memset(buffer, 0, MAX_LINE);
            recv(newsockfd, buffer, MAX_LINE, 0);
            printf("Romeo: %s", buffer);

            if (strcmp(buffer, "Bye") == 0) {
                break;
            }
        }

        close(newsockfd);
        puts("Connection closed");
    }

    close(sockfd);
    return 0;
}