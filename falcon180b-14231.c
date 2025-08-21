//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/resource.h>

#define MAX_CLIENTS 10
#define BUF_SIZE 1024
#define PORT 8080

int main() {
    int master_socket, client_socket[MAX_CLIENTS], client_socket_address_size;
    struct sockaddr_in server_addr, client_addr;
    char client_message[BUF_SIZE];
    int opt = 1;
    int addrlen = sizeof(client_addr);
    int max_sd;
    fd_set master_fds, read_fds;
    int activity;

    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(master_socket, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    FD_ZERO(&master_fds);
    FD_SET(master_socket, &master_fds);
    max_sd = master_socket;

    while (1) {
        read_fds = master_fds;
        if (select(max_sd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        for (int i = 0; i <= max_sd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == master_socket) {
                    addrlen = sizeof(client_addr);
                    if ((client_socket[0] = accept(master_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }
                    FD_SET(client_socket[0], &master_fds);
                    if (client_socket[0] > max_sd) {
                        max_sd = client_socket[0];
                    }
                    printf("Client connected on socket %d\n", client_socket[0]);
                } else {
                    if ((activity = recv(i, client_message, BUF_SIZE, 0)) <= 0) {
                        if (activity == 0) {
                            printf("Client disconnected on socket %d\n", i);
                            close(i);
                            FD_CLR(i, &master_fds);
                        } else {
                            perror("recv");
                        }
                    } else {
                        send(i, client_message, strlen(client_message), 0);
                    }
                }
            }
        }
    }

    return 0;
}