//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 4096
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in listen_addr, conn_addr;
    socklen_t addr_len;
    char buffer[MAX_LINE];

    // Create socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up listen address
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_port = htons(8080);
    listen_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(listen_fd, (struct sockaddr*)&listen_addr, sizeof(listen_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    if (listen(listen_fd, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept connection
        addr_len = sizeof(conn_addr);
        conn_fd = accept(listen_fd, (struct sockaddr*)&conn_addr, &addr_len);
        if (conn_fd == -1) {
            perror("accept");
            continue;
        }

        // Proxy connection
        while (1) {
            memset(buffer, 0, MAX_LINE);
            ssize_t bytes_received = recv(conn_fd, buffer, MAX_LINE, 0);
            if (bytes_received <= 0) {
                break;
            }

            ssize_t bytes_sent = send(conn_fd, buffer, bytes_received, 0);
            if (bytes_sent <= 0) {
                break;
            }
        }

        // Close connection
        close(conn_fd);
    }

    return 0;
}