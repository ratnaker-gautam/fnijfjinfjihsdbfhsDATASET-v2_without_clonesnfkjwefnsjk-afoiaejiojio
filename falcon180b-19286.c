//Falcon-180B DATASET v1.0 Category: Firewall ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_sock, conn_sock, opt = 1;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[BUF_SIZE];

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == 0) {
        printf("socket creation failed\n");
        exit(0);
    }

    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    bind(listen_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    listen(listen_sock, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        conn_sock = accept(listen_sock, (struct sockaddr *)&cli_addr, &clilen);

        if (conn_sock < 0) {
            printf("connection failed\n");
            exit(0);
        }

        while (1) {
            bzero(buffer, BUF_SIZE);
            recv(conn_sock, buffer, BUF_SIZE, 0);

            if (strcmp(buffer, "exit") == 0) {
                printf("client disconnected\n");
                close(conn_sock);
                break;
            }

            send(conn_sock, buffer, strlen(buffer), 0);
        }
    }

    close(listen_sock);
    return 0;
}