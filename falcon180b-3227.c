//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);
    char buffer[MAX_LINE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("socket failed\n");
        exit(1);
    }

    setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("bind failed\n");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        printf("listen failed\n");
        exit(1);
    }

    while (TRUE) {
        memset(buffer, 0, MAX_LINE);
        client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen);
        if (client_socket == -1) {
            printf("accept failed\n");
            exit(1);
        }

        printf("client connected\n");

        while (TRUE) {
            int bytes_received = recv(client_socket, buffer, MAX_LINE, 0);
            if (bytes_received <= 0) {
                printf("no data received\n");
                break;
            }

            printf("data received: %s", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                printf("send failed\n");
                exit(1);
            }
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}