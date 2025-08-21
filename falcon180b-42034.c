//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_sock, conn_sock;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    int addrlen = sizeof(cli_addr);

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == 0) {
        printf("Socket creation failed\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Bind failed\n");
        exit(0);
    }

    if (listen(listen_sock, BACKLOG) < 0) {
        printf("Listen failed\n");
        exit(0);
    }

    printf("Server is listening on port %d\n", PORT);

    while (TRUE) {
        conn_sock = accept(listen_sock, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);
        if (conn_sock < 0) {
            printf("Accept failed\n");
            exit(0);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (TRUE) {
            memset(buffer, 0, BUF_SIZE);
            if (recv(conn_sock, buffer, BUF_SIZE, 0) <= 0) {
                printf("Disconnected from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
                break;
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0) {
                break;
            }

            send(conn_sock, buffer, strlen(buffer), 0);
        }

        close(conn_sock);
    }

    close(listen_sock);
    return 0;
}