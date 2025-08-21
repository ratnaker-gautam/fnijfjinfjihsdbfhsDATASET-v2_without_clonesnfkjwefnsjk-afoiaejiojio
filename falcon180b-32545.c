//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_sock, conn_sock;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = TRUE;
    int addrlen = sizeof(cli_addr);
    char buffer[BUF_SIZE];

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == -1) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sock, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        conn_sock = accept(listen_sock, (struct sockaddr *)&cli_addr, &addrlen);
        if (conn_sock < 0) {
            printf("accept failed\n");
            exit(EXIT_FAILURE);
        }

        printf("connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (TRUE) {
            memset(buffer, 0, BUF_SIZE);
            if (recv(conn_sock, buffer, BUF_SIZE, 0) <= 0) {
                printf("recv failed\n");
                break;
            }

            printf("received message: %s", buffer);

            if (send(conn_sock, buffer, strlen(buffer), 0) <= 0) {
                printf("send failed\n");
                break;
            }

            if (strcmp(buffer, "bye") == 0) {
                printf("client disconnected\n");
                break;
            }
        }

        close(conn_sock);
    }

    close(listen_sock);
    return 0;
}