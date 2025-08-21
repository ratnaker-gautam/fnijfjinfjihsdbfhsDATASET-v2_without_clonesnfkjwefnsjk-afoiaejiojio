//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

void die(const char *s) {
    perror(s);
    exit(EXIT_FAILURE);
}

void echo(int sock) {
    char buf[BUF_SIZE];
    while (1) {
        memset(buf, 0, BUF_SIZE);
        int len = recv(sock, buf, BUF_SIZE, 0);
        if (len <= 0) {
            break;
        }
        send(sock, buf, len, 0);
    }
}

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        die("socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        die("bind");
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        die("listen");
    }

    while (1) {
        socklen_t addr_size = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_size);
        if (conn_fd == -1) {
            die("accept");
        }
        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        pid_t pid = fork();
        if (pid == -1) {
            die("fork");
        } else if (pid == 0) {
            close(listen_fd);
            echo(conn_fd);
            close(conn_fd);
            exit(EXIT_SUCCESS);
        } else {
            close(conn_fd);
        }
    }

    return 0;
}