//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LINE 1024
#define BACKLOG 10
#define TRUE 1
#define FALSE 0
#define PORT 8080
#define LISTEN_BACKLOG 10

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    int opt = TRUE;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[MAX_LINE];

    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(listen_socket, LISTEN_BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Proxy is listening on port %d\n", PORT);

    while (TRUE) {
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(1);
        }

        printf("Client connected\n");

        while (TRUE) {
            memset(buffer, 0, MAX_LINE);
            if (recv(client_socket, buffer, MAX_LINE, 0) <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            send(client_socket, buffer, strlen(buffer), 0);
        }
    }

    close(listen_socket);
    return 0;
}