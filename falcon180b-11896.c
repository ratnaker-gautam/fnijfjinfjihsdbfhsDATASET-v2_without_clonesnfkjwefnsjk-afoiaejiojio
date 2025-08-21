//Falcon-180B DATASET v1.0 Category: Chat server ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/select.h>
#include <netinet/in.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int master_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int addrlen, opt = 1;
    fd_set master_fds, read_fds;
    char buffer[BUFFER_SIZE];

    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8000);

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(master_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_ZERO(&master_fds);
    FD_SET(master_socket, &master_fds);
    addrlen = sizeof(struct sockaddr_in);

    while (1) {
        read_fds = master_fds;
        if (select(FD_SETSIZE, &read_fds, NULL, NULL, NULL) == -1) {
            printf("Error selecting sockets\n");
            exit(1);
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (FD_ISSET(client_socket[i], &read_fds)) {
                memset(buffer, 0, BUFFER_SIZE);
                if (recv(client_socket[i], buffer, BUFFER_SIZE, 0) <= 0) {
                    close(client_socket[i]);
                    FD_CLR(client_socket[i], &master_fds);
                    continue;
                }
                send(client_socket[i], buffer, strlen(buffer), 0);
            }
        }

        if (FD_ISSET(master_socket, &read_fds)) {
            if ((client_socket[0] = accept(master_socket, (struct sockaddr *)&client_addr[0], (socklen_t *)&addrlen)) == -1) {
                printf("Error accepting connection\n");
                exit(1);
            }
            FD_SET(client_socket[0], &master_fds);
            printf("Client connected\n");
        }
    }

    return 0;
}