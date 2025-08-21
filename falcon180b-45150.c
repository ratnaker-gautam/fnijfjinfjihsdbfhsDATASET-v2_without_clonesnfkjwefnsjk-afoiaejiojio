//Falcon-180B DATASET v1.0 Category: Networking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <time.h>

#define TRUE    1
#define FALSE   0
#define PORT    8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_sock, conn_sock;
    struct sockaddr_in listen_addr, conn_addr;
    int addr_len;
    char buffer[BUF_SIZE];

    if ((listen_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error: Socket creation failed\n");
        exit(1);
    }

    listen_addr.sin_family = AF_INET;
    listen_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    listen_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) == -1) {
        printf("Error: Bind failed\n");
        exit(1);
    }

    if (listen(listen_sock, BACKLOG) == -1) {
        printf("Error: Listen failed\n");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (TRUE) {
        addr_len = sizeof(conn_addr);
        if ((conn_sock = accept(listen_sock, (struct sockaddr *)&conn_addr, &addr_len)) == -1) {
            printf("Error: Accept failed\n");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(conn_addr.sin_addr), ntohs(conn_addr.sin_port));

        while (TRUE) {
            memset(buffer, 0, BUF_SIZE);
            if (recv(conn_sock, buffer, BUF_SIZE, 0) <= 0) {
                printf("Client disconnected\n");
                break;
            }

            printf("Received message: %s", buffer);

            if (send(conn_sock, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                printf("Error: Send failed\n");
                break;
            }
        }

        close(conn_sock);
    }

    close(listen_sock);
    return 0;
}