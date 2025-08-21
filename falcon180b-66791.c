//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_LINE 1024
#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;
    char buffer[MAX_LINE];

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        error("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("bind failed");
    }

    if (listen(listen_fd, 5) == -1) {
        error("listen failed");
    }

    while (1) {
        addrlen = sizeof(client_addr);
        if ((conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen)) == -1) {
            error("accept failed");
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_LINE);
            ssize_t bytes_received = recv(conn_fd, buffer, MAX_LINE, 0);
            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                break;
            }

            ssize_t bytes_sent = send(conn_fd, buffer, strlen(buffer), 0);
            if (bytes_sent == -1) {
                error("send failed");
            }
        }

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}