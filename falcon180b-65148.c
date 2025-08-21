//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define TRUE 1
#define FALSE 0
#define MAX_LINE 1024
#define PORT 8080
#define BACKLOG 5

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd, addrlen;
    struct sockaddr_in listen_addr, client_addr;
    char buffer[MAX_LINE];

    if (argc!= 2) {
        printf("Usage: %s <IP Address>\n", argv[0]);
        return 1;
    }

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    memset(&listen_addr, 0, sizeof(listen_addr));
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_port = htons(PORT);
    listen_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Proxy server listening on IP %s and port %d\n", argv[1], PORT);

    while (TRUE) {
        addrlen = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);

        if (conn_fd == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        printf("Connection accepted from IP %s and port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (TRUE) {
            memset(buffer, 0, MAX_LINE);
            if (recv(conn_fd, buffer, MAX_LINE, 0) <= 0) {
                printf("Error receiving data\n");
                close(conn_fd);
                break;
            }

            printf("Received data: %s", buffer);

            if (send(conn_fd, buffer, strlen(buffer), 0) <= 0) {
                printf("Error sending data\n");
                close(conn_fd);
                break;
            }
        }

        close(conn_fd);
    }

    close(listen_fd);

    return 0;
}