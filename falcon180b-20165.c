//Falcon-180B DATASET v1.0 Category: Networking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_len;
    char buffer[MAX_LINE];
    int ret;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(1);
    }

    ret = setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&(int){1}, sizeof(int));
    if (ret == -1) {
        perror("setsockopt");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    ret = bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        perror("bind");
        exit(1);
    }

    ret = listen(listen_fd, BACKLOG);
    if (ret == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        client_len = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (conn_fd == -1) {
            perror("accept");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_LINE);
            ret = recv(conn_fd, buffer, MAX_LINE, 0);
            if (ret <= 0) {
                if (ret == 0) {
                    printf("Client disconnected\n");
                } else {
                    perror("recv");
                }
                close(conn_fd);
                break;
            }

            printf("Received data: %s\n", buffer);

            ret = send(conn_fd, buffer, strlen(buffer), 0);
            if (ret == -1) {
                perror("send");
                close(conn_fd);
                break;
            }
        }
    }

    close(listen_fd);
    return 0;
}