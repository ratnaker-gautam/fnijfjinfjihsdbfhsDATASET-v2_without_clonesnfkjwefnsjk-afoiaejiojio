//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_size;
    char buffer[1024];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    printf("socket created\n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    printf("bind done\n");

    if (listen(listen_fd, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    printf("listening...\n");

    while (TRUE) {
        cli_size = sizeof(cli_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &cli_size);
        if (conn_fd < 0) {
            printf("accept failed\n");
            exit(EXIT_FAILURE);
        }

        printf("client connected\n");

        while (TRUE) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(conn_fd, buffer, sizeof(buffer), 0) <= 0) {
                printf("client disconnected\n");
                close(conn_fd);
                break;
            }

            printf("message received: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0) {
                send(conn_fd, "bye", sizeof("bye"), 0);
                break;
            }
        }
    }

    close(listen_fd);
    return 0;
}