//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[MAX_LINE];
    pid_t child_pid;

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

    if (listen(listen_fd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    printf("HTTP Proxy started on port %d\n", PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_size);
        if (conn_fd == -1) {
            perror("accept");
            continue;
        }

        client_sock = dup(conn_fd);
        if (client_sock == -1) {
            perror("dup");
            close(conn_fd);
            continue;
        }

        child_pid = fork();
        if (child_pid == -1) {
            perror("fork");
            close(client_sock);
            close(conn_fd);
            continue;
        } else if (child_pid == 0) {
            close(listen_fd);
            dup2(client_sock, 0);
            dup2(client_sock, 1);
            execlp("./proxy.sh", "proxy.sh", NULL);
            perror("execlp");
            exit(1);
        } else {
            close(client_sock);
        }
    }

    return 0;
}