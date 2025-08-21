//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {

    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        error_handling("Error creating socket");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("Error binding socket");
        exit(1);
    }

    listen(sockfd, 5);

    clientlen = sizeof(cli_addr);

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clientlen);

    if (newsockfd < 0) {
        error_handling("Error accepting connection");
        exit(1);
    }

    printf("Connection established with client %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {

        bzero(buffer, BUF_SIZE);

        memset(buffer, '*', BUF_SIZE);

        send(newsockfd, buffer, strlen(buffer), 0);

    }

    close(newsockfd);
    close(sockfd);

    return 0;
}

void error_handling(char *message) {

    fprintf(stderr, "Error: %s\n", message);
    exit(1);
}