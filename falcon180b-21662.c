//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define MAX_LINE 4096

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    char buffer[MAX_LINE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(1);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_fd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    printf("HTTP Proxy Server is running on port 8080\n");

    while (1) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (conn_fd == -1) {
            perror("accept");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_LINE);
            if (recv(conn_fd, buffer, MAX_LINE, 0) <= 0) {
                close(conn_fd);
                break;
            }

            printf("Received: %s", buffer);

            if (strstr(buffer, "GET /") == buffer) {
                char host[MAX_LINE];
                char path[MAX_LINE];

                sscanf(buffer, "GET /%s HTTP/1.1", path);
                sscanf(path, "http://%[^/]", host);

                char request[MAX_LINE];
                sprintf(request, "GET %s HTTP/1.1\r\nHost: %s\r\n\r\n", path, host);

                send(conn_fd, request, strlen(request), 0);
            } else {
                send(conn_fd, buffer, strlen(buffer), 0);
            }
        }

        close(conn_fd);
    }

    return 0;
}