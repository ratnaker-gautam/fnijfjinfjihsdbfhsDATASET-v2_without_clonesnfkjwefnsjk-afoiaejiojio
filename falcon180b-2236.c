//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define BUFF_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    char buff[BUFF_SIZE];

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

    if (listen(listen_fd, 5) < 0) {
        printf("listen failed\n");
        exit(1);
    }

    while (TRUE) {
        printf("waiting for connection...\n");
        if ((conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, sizeof(cli_addr))) < 0) {
            printf("accept failed\n");
            exit(1);
        }

        printf("connection established with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (TRUE) {
            bzero(buff, BUFF_SIZE);
            if (recv(conn_fd, buff, BUFF_SIZE, 0) <= 0) {
                printf("client disconnected\n");
                close(conn_fd);
                break;
            }

            printf("received message: %s\n", buff);

            if (send(conn_fd, buff, strlen(buff), 0) < 0) {
                printf("send failed\n");
                close(conn_fd);
                break;
            }
        }
    }

    close(listen_fd);
    return 0;
}