//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main(int argc, char **argv) {
    int sockfd, portno, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sockfd, 3);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&n);
        if (newsockfd < 0) {
            perror("accept");
            exit(1);
        }

        bzero(buffer, 1024);
        n = recv(newsockfd, buffer, 1024, 0);
        if (n < 0) {
            perror("recv");
            exit(1);
        }

        if (strcmp(buffer, "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n") == 0) {
            printf("Server: %s\r\nContent-Type: text/html\r\nContent-Length: 13\r\n\r\nHello World\r\n");
            send(newsockfd, buffer, strlen(buffer), 0);
        } else {
            printf("Unknown request: %s\r\n", buffer);
        }

        close(newsockfd);
    }

    return 0;
}