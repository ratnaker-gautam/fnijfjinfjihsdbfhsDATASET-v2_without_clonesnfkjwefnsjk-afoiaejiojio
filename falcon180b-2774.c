//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define BUFSIZE 1024
#define TRUE 1
#define FALSE 0
#define SERVER_PORT 80
#define TIME_OUT 30

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;
    char buf[BUFSIZE];
    int n;
    int opt = TRUE;
    int timeout = TIME_OUT;

    if (argc!= 3) {
        printf("Usage: %s <IP> <port>\n", argv[0]);
        exit(1);
    }

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("socket failed\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("bind failed\n");
        exit(1);
    }

    if (listen(listen_fd, 5) == -1) {
        printf("listen failed\n");
        exit(1);
    }

    while (opt) {
        addrlen = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (conn_fd == -1) {
            printf("accept failed\n");
            exit(1);
        }

        setsockopt(conn_fd, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
        setsockopt(conn_fd, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

        while (TRUE) {
            n = recv(conn_fd, buf, BUFSIZE, 0);
            if (n <= 0) {
                printf("recv failed\n");
                break;
            }

            send(conn_fd, buf, n, 0);
        }

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}