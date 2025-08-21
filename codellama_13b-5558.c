//Code Llama-13B DATASET v1.0 Category: Simple HTTP Proxy ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define BUF_SIZE 1024
#define PORT 8080

int main() {
    int listen_fd, conn_fd, n;
    char buf[BUF_SIZE];
    struct sockaddr_in servaddr, cliaddr;
    socklen_t cliaddr_len = sizeof(cliaddr);

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket() failed");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind() failed");
        exit(1);
    }

    if (listen(listen_fd, 10) == -1) {
        perror("listen() failed");
        exit(1);
    }

    while (1) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&cliaddr, &cliaddr_len);
        if (conn_fd == -1) {
            perror("accept() failed");
            exit(1);
        }

        while (1) {
            n = recv(conn_fd, buf, BUF_SIZE, 0);
            if (n == -1) {
                perror("recv() failed");
                exit(1);
            } else if (n == 0) {
                break;
            }

            n = send(conn_fd, buf, n, 0);
            if (n == -1) {
                perror("send() failed");
                exit(1);
            }
        }

        close(conn_fd);
    }

    close(listen_fd);

    return 0;
}