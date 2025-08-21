//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 5
#define MAXLINE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAXLINE];

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        error_handling("socket failed");
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        error_handling("bind failed");
    }

    if (listen(listenfd, BACKLOG) == -1) {
        error_handling("listen failed");
    }

    while (1) {
        socklen_t clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd == -1) {
            error_handling("accept failed");
        }

        send(connfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<!DOCTYPE html>\n<html>\n<head>\n<title>Welcome to Ada Lovelace's TCP/IP Server</title>\n</head>\n<body>\n<h1>Hello, World!</h1>\n</body>\n</html>\n", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<!DOCTYPE html>\n<html>\n<head>\n<title>Welcome to Ada Lovelace's TCP/IP Server</title>\n</head>\n<body>\n<h1>Hello, World!</h1>\n</body>\n</html>\n"), 0);
        close(connfd);
    }

    return 0;
}