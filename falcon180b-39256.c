//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_DATA_SIZE 1024

int main() {
    int listen_sock, conn_sock, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_DATA_SIZE];

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == -1) {
        printf("Socket creation failed\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Bind failed\n");
        exit(1);
    }

    if (listen(listen_sock, BACKLOG) < 0) {
        printf("Listen failed\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    addrlen = sizeof(cli_addr);
    while (1) {
        conn_sock = accept(listen_sock, (struct sockaddr *)&cli_addr, &addrlen);
        if (conn_sock < 0) {
            printf("Accept failed\n");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, MAX_DATA_SIZE);
            memset(buffer, '*', MAX_DATA_SIZE);
            send(conn_sock, buffer, MAX_DATA_SIZE, 0);

            bzero(buffer, MAX_DATA_SIZE);
            memset(buffer, '*', MAX_DATA_SIZE);
            int bytes_received = recv(conn_sock, buffer, MAX_DATA_SIZE, 0);
            if (bytes_received <= 0) {
                printf("Connection closed by client\n");
                close(conn_sock);
                break;
            }

            printf("Received data: %s\n", buffer);
        }
    }

    close(listen_sock);
    return 0;
}