//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>

#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket, max_fd, active_fd, new_socket, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buf[BUF_SIZE];
    int opt = 1;
    fd_set master_fds, read_fds;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr))) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, BACKLOG)) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    FD_SET(server_socket, &master_fds);
    max_fd = server_socket;

    while (1) {
        read_fds = master_fds;
        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        for (active_fd = 0; active_fd <= max_fd; active_fd++) {
            if (FD_ISSET(active_fd, &read_fds)) {
                if (active_fd == server_socket) {
                    addrlen = sizeof(client_addr);
                    new_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
                    if (new_socket == -1) {
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }

                    FD_SET(new_socket, &master_fds);
                    max_fd = new_socket > max_fd? new_socket : max_fd;

                    printf("New client connected on socket %d\n", new_socket);
                } else {
                    if ((recv(active_fd, buf, BUF_SIZE, 0)) <= 0) {
                        close(active_fd);
                        FD_CLR(active_fd, &master_fds);
                        printf("Client disconnected on socket %d\n", active_fd);
                    } else {
                        send(active_fd, buf, strlen(buf), 0);
                    }
                }
            }
        }
    }

    return 0;
}