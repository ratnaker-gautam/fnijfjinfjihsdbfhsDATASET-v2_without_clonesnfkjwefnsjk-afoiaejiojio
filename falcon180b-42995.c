//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buf[BUF_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1) {
        printf("socket creation failed\n");
        exit(1);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(1);
    }

    listen(listen_fd, BACKLOG);

    while (1) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        if (conn_fd < 0) {
            printf("accept connection failed\n");
            exit(1);
        }

        printf("Connection with client established\n");

        while (1) {
            memset(buf, 0, BUF_SIZE);

            if (recv(conn_fd, buf, BUF_SIZE, 0) <= 0) {
                printf("recv failed\n");
                break;
            }

            printf("Received message: %s\n", buf);

            if (send(conn_fd, buf, strlen(buf), 0) <= 0) {
                printf("send failed\n");
                break;
            }
        }

        close(conn_fd);
    }

    close(listen_fd);

    return 0;
}

void error_handling(char *message) {
    fputs(message, stderr);
    fputc('\n', stderr);
    exit(1);
}