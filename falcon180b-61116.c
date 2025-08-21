//Falcon-180B DATASET v1.0 Category: Networking ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        error("socket failed");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("bind failed");

    if (listen(listen_fd, BACKLOG) < 0)
        error("listen");

    while (1) {
        addr_len = sizeof(struct sockaddr_in);
        if ((conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_len)) < 0)
            error("accept");

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[BUFFER_SIZE];
        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(conn_fd, buffer, BUFFER_SIZE, 0) <= 0) {
                close(conn_fd);
                break;
            }

            printf("Received message: %s\n", buffer);

            if (send(conn_fd, buffer, strlen(buffer), 0) < 0) {
                close(conn_fd);
                break;
            }
        }
    }

    close(listen_fd);
    return 0;
}