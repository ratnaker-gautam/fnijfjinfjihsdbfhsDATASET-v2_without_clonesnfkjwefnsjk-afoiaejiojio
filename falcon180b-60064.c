//Falcon-180B DATASET v1.0 Category: Networking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFERSIZE 1024

void error_handling(char *message);

int main() {
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFERSIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error_handling("socket failed");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("bind failed");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        error_handling("listen failed");
        exit(1);
    }

    while (1) {
        clientlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clientlen);
        if (newsockfd < 0) {
            error_handling("accept failed");
            exit(1);
        }
        printf("Connection from %s on port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
        send(newsockfd, "Welcome to the server", strlen("Welcome to the server"), 0);
        close(newsockfd);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}