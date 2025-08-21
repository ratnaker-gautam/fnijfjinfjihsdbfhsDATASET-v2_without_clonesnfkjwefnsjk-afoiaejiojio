//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENT 10
#define MAX_DATA_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_fd, client_fd, conn_fd[MAX_CLIENT], max_fd, ret, i, sd;
    struct sockaddr_in server_addr, client_addr;
    char message[MAX_DATA_SIZE];
    fd_set master_fds, read_fds;

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    FD_SET(listen_fd, &master_fds);
    max_fd = listen_fd;

    while (TRUE) {
        read_fds = master_fds;

        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            printf("select failed\n");
            exit(EXIT_FAILURE);
        }

        for (i = 0; i <= max_fd; i++) {
            sd = accept(listen_fd, (struct sockaddr *)&client_addr, sizeof(client_addr));

            if (sd > 0) {
                printf("Client connected\n");

                if (FD_ISSET(sd, &master_fds)) {
                    FD_SET(sd, &master_fds);
                    FD_SET(sd, &read_fds);
                    max_fd = sd;
                }
            }
        }

        for (i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == listen_fd) {
                    printf("Accepting new client\n");
                    continue;
                }
                else {
                    ret = recv(i, message, MAX_DATA_SIZE, 0);

                    if (ret <= 0) {
                        printf("Client disconnected\n");

                        close(i);

                        FD_CLR(i, &master_fds);
                        FD_CLR(i, &read_fds);

                        for (int j = 0; j < MAX_CLIENT; j++) {
                            if (conn_fd[j] == i) {
                                conn_fd[j] = -1;
                                break;
                            }
                        }

                        break;
                    }

                    printf("Received message: %s", message);
                }
            }
        }
    }

    return 0;
}