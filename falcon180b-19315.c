//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    len = sizeof(cli_addr);
    puts("Waiting for connection...");

    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    puts("Connection accepted");

    while (1) {
        bzero(buffer, MAX);
        len = recv(newsockfd, buffer, MAX, 0);
        if (len <= 0) {
            if (len == 0)
                puts("Client disconnected");
            else
                perror("recv failed");
            break;
        }
        send(newsockfd, buffer, len, 0);
    }

    close(newsockfd);
    close(sockfd);
    return 0;
}