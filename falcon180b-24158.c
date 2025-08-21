//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_size;
    char buffer[1024];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("socket failed");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed");
        exit(0);
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        printf("listen failed");
        exit(0);
    }

    while (TRUE) {
        cli_size = sizeof(cli_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &cli_size);
        if (conn_fd < 0) {
            printf("accept failed");
            exit(0);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (TRUE) {
            bzero(buffer, sizeof(buffer));
            memset(buffer, '*', sizeof(buffer));

            if (send(conn_fd, buffer, sizeof(buffer), 0) == -1) {
                printf("send failed");
                exit(0);
            }

            if (recv(conn_fd, buffer, sizeof(buffer), 0) <= 0) {
                printf("recv failed");
                exit(0);
            }

            printf("Received data: %s\n", buffer);
        }

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}