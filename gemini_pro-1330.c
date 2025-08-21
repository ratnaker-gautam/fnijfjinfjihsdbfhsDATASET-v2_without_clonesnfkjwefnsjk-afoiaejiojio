//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define MAX_BUF_SIZE 512

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_addr_len;
    char buffer[MAX_BUF_SIZE];
    int n;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(SERVER_PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    cli_addr_len = sizeof(cli_addr);

    while (1) {
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &cli_addr_len)) < 0) {
            perror("accept");
            continue;
        }

        bzero(buffer, MAX_BUF_SIZE);
        n = read(newsockfd, buffer, MAX_BUF_SIZE);
        if (n < 0) {
            perror("read");
            close(newsockfd);
            continue;
        }

        printf("Received: %s", buffer);

        bzero(buffer, MAX_BUF_SIZE);
        strcpy(buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello World!</h1></body></html>\r\n");
        n = write(newsockfd, buffer, strlen(buffer));
        if (n < 0) {
            perror("write");
            close(newsockfd);
            continue;
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}