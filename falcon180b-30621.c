//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd, new_socket;
    struct sockaddr_in ser_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);
    char buffer[BUF_SIZE];
    fd_set master_fds, read_fds;
    int max_sd;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    ser_addr.sin_family = AF_INET;
    ser_addr.sin_addr.s_addr = INADDR_ANY;
    ser_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&ser_addr, sizeof(ser_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    FD_SET(listen_fd, &master_fds);
    max_sd = listen_fd;

    while (1) {
        read_fds = master_fds;

        if (select(max_sd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        for (int i = 0; i <= max_sd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == listen_fd) {
                    addrlen = sizeof(cli_addr);
                    new_socket = accept(listen_fd, (struct sockaddr *)&cli_addr, &addrlen);

                    if (new_socket < 0) {
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }

                    FD_SET(new_socket, &master_fds);

                    if (new_socket > max_sd) {
                        max_sd = new_socket;
                    }

                    printf("New connection, socket fd is %d\n", new_socket);
                } else {
                    if (recv(i, buffer, BUF_SIZE, 0) <= 0) {
                        close(i);
                        FD_CLR(i, &master_fds);

                        printf("Connection on socket %d closed\n", i);
                    } else {
                        send(i, buffer, strlen(buffer), 0);
                    }
                }
            }
        }
    }

    close(listen_fd);
    return 0;
}