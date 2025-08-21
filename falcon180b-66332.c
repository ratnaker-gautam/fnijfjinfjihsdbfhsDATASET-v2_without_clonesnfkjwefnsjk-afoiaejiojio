//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define BACKLOG 10
#define TRUE 1
#define FALSE 0

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd, ret;
    struct sockaddr_in listen_addr, conn_addr;
    socklen_t conn_len;
    char buffer[MAX_LINE];
    int opt = TRUE;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&listen_addr, 0, sizeof(listen_addr));
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_port = htons(8080);
    listen_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    ret = bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr));
    if (ret == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    ret = listen(listen_fd, BACKLOG);
    if (ret == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        conn_len = sizeof(conn_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&conn_addr, &conn_len);
        if (conn_fd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        ret = send(conn_fd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n", 54, 0);
        if (ret == -1) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        while ((ret = recv(conn_fd, buffer, MAX_LINE, 0)) > 0) {
            ret = send(conn_fd, buffer, ret, 0);
            if (ret == -1) {
                perror("send");
                exit(EXIT_FAILURE);
            }
        }

        close(conn_fd);
    }

    return 0;
}