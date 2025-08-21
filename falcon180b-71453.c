//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_LINE 1024
#define SERVER_PORT 80
#define PROXY_PORT 8080

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t server_len, client_len;
    char buffer[MAX_LINE];

    if (argc!= 2) {
        printf("Usage: %s <IP address of the server>\n", argv[0]);
        exit(1);
    }

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("Socket creation failed\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Bind failed\n");
        exit(1);
    }

    if (listen(listen_fd, 5) == -1) {
        printf("Listen failed\n");
        exit(1);
    }

    printf("Proxy server started on port %d\n", PROXY_PORT);

    while (1) {
        client_len = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (conn_fd == -1) {
            printf("Accept failed\n");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        do {
            memset(buffer, 0, MAX_LINE);
            if (recv(conn_fd, buffer, MAX_LINE, 0) <= 0) {
                printf("Client disconnected\n");
                break;
            }

            send(conn_fd, buffer, strlen(buffer), 0);
        } while (1);

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}