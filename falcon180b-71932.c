//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int main() {
    int listen_sd, conn_sd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_size;
    char buffer[1024];
    int n;

    listen_sd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_sd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sd, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        cli_size = sizeof(cli_addr);
        conn_sd = accept(listen_sd, (struct sockaddr *)&cli_addr, &cli_size);

        if (conn_sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection on socket %d\n", conn_sd);

        while (TRUE) {
            memset(buffer, 0, sizeof(buffer));
            n = recv(conn_sd, buffer, 1024, 0);

            if (n <= 0) {
                printf("Client disconnected\n");
                close(conn_sd);
                break;
            }

            printf("Received message: %s", buffer);
        }
    }

    return 0;
}