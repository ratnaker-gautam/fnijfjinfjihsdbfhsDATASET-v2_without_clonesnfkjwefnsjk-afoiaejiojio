//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define SERVER_PORT 8080

void server() {
    int listen_fd, conn_fd, portno;
    struct sockaddr_in server_addr;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(listen_fd, 5);

    while (1) {
        conn_fd = accept(listen_fd, NULL, NULL);
        printf("Client connected\n");

        char buf[1024];
        while (read(conn_fd, buf, 1024) > 0) {
            write(conn_fd, buf, strlen(buf));
        }

        close(conn_fd);
    }
}

void client(const char* host, int port) {
    int conn_fd;
    struct sockaddr_in server_addr;
    int addrlen = sizeof(server_addr);

    conn_fd = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host);

    connect(conn_fd, (struct sockaddr *)&server_addr, addrlen);

    char buf[1024];
    while (read(conn_fd, buf, 1024) > 0) {
        write(conn_fd, buf, strlen(buf));
    }

    close(conn_fd);
}

int main() {
    server();
    return 0;
}