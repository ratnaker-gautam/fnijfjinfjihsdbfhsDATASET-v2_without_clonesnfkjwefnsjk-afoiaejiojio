//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int listening_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen, new_socket;
    char buffer[MAX_LINE];

    listening_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listening_socket == -1) {
        printf("socket failed\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("bind failed\n");
        close(listening_socket);
        return 1;
    }

    if (listen(listening_socket, BACKLOG) == -1) {
        printf("listen failed\n");
        close(listening_socket);
        return 1;
    }

    while (TRUE) {
        addrlen = sizeof(client_addr);
        new_socket = accept(listening_socket, (struct sockaddr *)&client_addr, &addrlen);

        if (new_socket == -1) {
            printf("accept failed\n");
            continue;
        }

        printf("Connection from: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (TRUE) {
            memset(buffer, 0, MAX_LINE);

            if (recv(new_socket, buffer, MAX_LINE, 0) <= 0) {
                printf("recv failed\n");
                close(new_socket);
                break;
            }

            printf("Received message: %s", buffer);

            if (send(new_socket, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                printf("send failed\n");
                close(new_socket);
                break;
            }
        }

        close(new_socket);
    }

    close(listening_socket);
    return 0;
}