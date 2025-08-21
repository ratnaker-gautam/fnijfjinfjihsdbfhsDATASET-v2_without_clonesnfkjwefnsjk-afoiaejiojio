//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 1024

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = INADDR_ANY;
        cli_addr.sin_port = 0;

        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        if (conn_fd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection with client established\n");

        bzero(buffer, MAX);
        send(conn_fd, "Welcome to the server", strlen("Welcome to the server"), 0);

        while (1) {
            bzero(buffer, MAX);
            recv(conn_fd, buffer, MAX, 0);

            if (strcmp(buffer, "exit") == 0) {
                printf("Client disconnected\n");
                close(conn_fd);
                break;
            }

            printf("Echoing message: %s\n", buffer);
            send(conn_fd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}