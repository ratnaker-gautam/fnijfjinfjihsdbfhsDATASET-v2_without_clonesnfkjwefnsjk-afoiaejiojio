//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BACKLOG 5
#define MAX_LINE 1024

void die(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[MAX_LINE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        die("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        die("bind failed");
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        die("listen failed");
    }

    while (1) {
        addr_size = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr*)&client_addr, &addr_size);
        if (conn_fd == -1) {
            die("accept failed");
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_LINE);
            if (recv(conn_fd, buffer, MAX_LINE, 0) <= 0) {
                close(conn_fd);
                break;
            }

            printf("Received message: %s", buffer);

            if (send(conn_fd, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                die("send failed");
            }
        }

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}