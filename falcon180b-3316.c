//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define MAX_LINE 4096
#define BACKLOG 10

char *method = "GET";
char *request = "HTTP/1.1";
char *version = "200 OK";

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int create_socket(int port) {
    int sockfd;
    struct sockaddr_in serv_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("bind failed");
    }

    if (listen(sockfd, BACKLOG) < 0) {
        error("listen failed");
    }

    return sockfd;
}

int main(int argc, char *argv[]) {
    int sockfd;
    int newsockfd;
    struct sockaddr_in addr;
    socklen_t addr_len;
    char buffer[MAX_LINE];

    sockfd = create_socket(8080);

    while (1) {
        addr_len = sizeof(addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&addr, &addr_len);

        if (newsockfd < 0) {
            error("accept failed");
        }

        printf("Connection from %s:%d\n", inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_LINE);
            if (recv(newsockfd, buffer, MAX_LINE, 0) <= 0) {
                break;
            }

            printf("Received: %s", buffer);

            if (strstr(buffer, "\r\n\r\n")!= NULL) {
                break;
            }
        }

        close(newsockfd);
    }

    return 0;
}