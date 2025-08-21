//Falcon-180B DATASET v1.0 Category: Networking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    int addrlen = sizeof(cli_addr);
    char *message = "Welcome to the server!";
    int bytes;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        bytes = send(newsockfd, message, strlen(message), 0);
        if (bytes < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        bzero(buffer, BUF_SIZE);
        bytes = recv(newsockfd, buffer, BUF_SIZE, 0);
        if (bytes < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Received message: %s\n", buffer);

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}