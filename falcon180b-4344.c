//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/time.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define TIMEOUT 5

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd, addrlen, new_socket;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("socket failed\n");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(1);
    }

    while (TRUE) {
        addrlen = sizeof(cli_addr);
        if ((conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &addrlen)) < 0) {
            printf("accept failed\n");
            exit(1);
        }

        printf("new connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        if ((new_socket = fork()) < 0) {
            printf("fork failed\n");
            exit(1);
        } else if (new_socket == 0) {
            close(listen_fd);
            for (int i = 0; i < 3; i++) {
                close(i);
            }

            dup2(conn_fd, 0);
            dup2(conn_fd, 1);
            dup2(conn_fd, 2);

            execlp("ls", "ls", "-l", NULL);

            printf("execlp failed\n");
            exit(1);
        } else {
            close(conn_fd);
        }
    }

    return 0;
}