//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024
#define SERVER_ADDR "127.0.0.1"
#define SERVER_PORT "8080"

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    int addrlen = sizeof(cli_addr);
    int client_socket;
    char *message = "Hello from the server!";
    int ret;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    ret = bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret == -1) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    ret = listen(listen_fd, BACKLOG);
    if (ret == -1) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %s\n", PORT);

    while (TRUE) {
        client_socket = accept(listen_fd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);
        if (client_socket == -1) {
            printf("accept failed\n");
            exit(EXIT_FAILURE);
        }

        send(client_socket, message, strlen(message), 0);
        close(client_socket);
    }

    close(listen_fd);
    return 0;
}