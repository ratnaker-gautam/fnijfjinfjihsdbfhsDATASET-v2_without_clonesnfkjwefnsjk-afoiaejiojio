//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define BUFFER_SIZE 4096
#define PROXY_PORT 8080
#define PROXY_ADDR "127.0.0.1"
#define HTTP_REQUEST_METHOD "GET"

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void listen_on_port(int port) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error("socket failed");
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("bind failed");
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            error("accept failed");
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        char buffer[MAX_LINE];
        bzero(buffer, MAX_LINE);
        send(newsockfd, HTTP_REQUEST_METHOD, strlen(HTTP_REQUEST_METHOD), 0);
        send(newsockfd, " / HTTP/1.1\r\nHost: www.example.com\r\n\r\n", strlen(" / HTTP/1.1\r\nHost: www.example.com\r\n\r\n"), 0);

        do {
            int bytes_received = recv(newsockfd, buffer, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                break;
            }

            send(sockfd, buffer, bytes_received, 0);
        } while (1);

        close(newsockfd);
    }
}

int main() {
    listen_on_port(PROXY_PORT);
    return 0;
}