//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_LINE_LEN 1024

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd, new_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;
    char buffer[MAX_LINE_LEN];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        addr_len = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (conn_fd == -1) {
            perror("accept");
            exit(1);
        }

        printf("Accepted connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        new_socket = fork();
        if (new_socket == 0) {
            // Child process
            close(listen_fd);
            dup2(conn_fd, 0);
            dup2(conn_fd, 1);
            dup2(conn_fd, 2);
            close(conn_fd);

            execlp("cat", "cat", NULL);
            perror("execlp");
            exit(1);
        } else if (new_socket < 0) {
            perror("fork");
            exit(1);
        } else {
            // Parent process
            close(conn_fd);
        }
    }

    return 0;
}