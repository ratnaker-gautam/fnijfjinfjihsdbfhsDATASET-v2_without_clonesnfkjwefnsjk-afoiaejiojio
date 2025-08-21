//Falcon-180B DATASET v1.0 Category: Firewall ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

int main() {
    int listen_fd, conn_fd, opt = 1, len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_fd, 3) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Firewall is running on port 8080\n");

    while (1) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &len);
        if (conn_fd == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        char *ip = inet_ntoa(client_addr.sin_addr);
        printf("Connection from %s:%d\n", ip, ntohs(client_addr.sin_port));

        close(conn_fd);
    }

    return 0;
}