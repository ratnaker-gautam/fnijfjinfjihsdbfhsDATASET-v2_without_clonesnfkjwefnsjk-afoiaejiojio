//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE 1024
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd, addrlen;
    struct sockaddr_in listen_addr, client_addr;
    char buffer[MAX_LINE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket");
        exit(1);
    }

    listen_addr.sin_family = AF_INET;
    listen_addr.sin_port = htons(8080);
    listen_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Proxy server started on port 8080\n");

    addrlen = sizeof(client_addr);

    while (1) {
        int client_conn = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (client_conn < 0) {
            perror("accept");
            continue;
        }

        conn_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (conn_fd < 0) {
            perror("socket");
            close(client_conn);
            continue;
        }

        connect(conn_fd, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (connect(conn_fd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("connect");
            close(client_conn);
            close(conn_fd);
            continue;
        }

        while (1) {
            memset(buffer, 0, MAX_LINE);
            if (read(client_conn, buffer, MAX_LINE) <= 0) {
                close(client_conn);
                close(conn_fd);
                break;
            }

            if (write(conn_fd, buffer, strlen(buffer)) <= 0) {
                close(client_conn);
                close(conn_fd);
                break;
            }

            if (read(conn_fd, buffer, MAX_LINE) <= 0) {
                close(client_conn);
                close(conn_fd);
                break;
            }

            if (write(client_conn, buffer, strlen(buffer)) <= 0) {
                close(client_conn);
                close(conn_fd);
                break;
            }
        }
    }

    return 0;
}