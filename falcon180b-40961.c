//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_size;
    char buffer[MAX_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("socket failed\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        printf("bind failed\n");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        printf("listen failed\n");
        exit(1);
    }

    printf("server listening on port %d\n", PORT);

    while (1) {
        cli_size = sizeof(cli_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &cli_size);
        if (conn_fd == -1) {
            printf("accept failed\n");
            exit(1);
        }

        printf("client connected with ip address: %s and port: %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_SIZE);
            if (recv(conn_fd, buffer, MAX_SIZE, 0) == -1) {
                printf("recv failed\n");
                exit(1);
            }

            if (strcmp(buffer, "exit") == 0) {
                printf("client disconnected\n");
                break;
            }

            printf("received message: %s\n", buffer);

            if (send(conn_fd, buffer, strlen(buffer), 0) == -1) {
                printf("send failed\n");
                exit(1);
            }
        }

        close(conn_fd);
    }

    return 0;
}