//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024
#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    int len;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        fprintf(stderr, "socket failed\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        fprintf(stderr, "bind failed\n");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        fprintf(stderr, "listen failed\n");
        exit(1);
    }

    while (true) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &len);
        if (conn_fd == -1) {
            fprintf(stderr, "accept failed\n");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (true) {
            memset(buffer, 0, BUF_SIZE);
            len = recv(conn_fd, buffer, BUF_SIZE, 0);
            if (len <= 0) {
                fprintf(stderr, "recv failed\n");
                break;
            }

            printf("Received message: %s\n", buffer);

            if (send(conn_fd, buffer, strlen(buffer), 0) <= 0) {
                fprintf(stderr, "send failed\n");
                break;
            }
        }

        close(conn_fd);
    }

    return 0;
}