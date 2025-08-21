//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);
    char buffer[BUF_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1) {
        printf("socket failed\n");
        exit(1);
    }

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        printf("setsockopt failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("bind failed\n");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        printf("listen failed\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (TRUE) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (conn_fd == -1) {
            printf("accept failed\n");
            exit(1);
        }

        printf("Client connected\n");

        while (TRUE) {
            memset(buffer, 0, sizeof(buffer));

            if (recv(conn_fd, buffer, BUF_SIZE, 0) == 0) {
                printf("Client disconnected\n");
                close(conn_fd);
                break;
            }

            printf("Message received: %s\n", buffer);

            if (send(conn_fd, buffer, strlen(buffer), 0) == -1) {
                printf("send failed\n");
                exit(1);
            }
        }
    }

    close(listen_fd);
    return 0;
}