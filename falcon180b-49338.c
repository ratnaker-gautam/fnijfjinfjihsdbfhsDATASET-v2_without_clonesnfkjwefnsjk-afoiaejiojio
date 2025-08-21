//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUF_SIZE 1024
#define PORT 8080
#define BACKLOG 10

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);
    char buffer[BUF_SIZE];

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("socket failed");
    }

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error_handling("setsockopt");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        error_handling("listen");
    }

    while (1) {
        if ((conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen)) < 0) {
            error_handling("accept");
        }

        printf("Connection from: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        if (fork() == 0) {
            close(listen_fd);

            while (1) {
                bzero(buffer, BUF_SIZE);
                int bytes_received = recv(conn_fd, buffer, BUF_SIZE, 0);

                if (bytes_received <= 0) {
                    break;
                }

                printf("Received message: %s\n", buffer);
                send(conn_fd, buffer, bytes_received, 0);
            }

            close(conn_fd);
            exit(0);
        } else {
            close(conn_fd);
        }
    }

    return 0;
}