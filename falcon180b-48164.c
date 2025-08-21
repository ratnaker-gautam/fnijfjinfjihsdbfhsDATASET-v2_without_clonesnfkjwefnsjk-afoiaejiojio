//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 100

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == 0) {
        printf("socket creation failed\n");
        exit(0);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    if (listen(listen_fd, 5) < 0) {
        printf("listen failed\n");
        exit(0);
    }

    while (1) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        if (conn_fd < 0) {
            printf("connection failed\n");
            exit(0);
        }

        printf("client connected with ip %s and port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, sizeof(buffer));

            if (recv(conn_fd, buffer, sizeof(buffer), 0) <= 0) {
                printf("client disconnected\n");
                close(conn_fd);
                break;
            }

            printf("client message: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                printf("client exited\n");
                close(conn_fd);
                break;
            }

            send(conn_fd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}