//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_LENGTH 1024
#define TIMEOUT 5

int main(int argc, char *argv[]) {
    int listen_socket, client_socket, max_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen, new_socket;
    char buffer[MAX_REQUEST_LENGTH];
    fd_set master_fds, read_fds;
    int max_fd, retval;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("socket failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("bind failed\n");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        printf("listen failed\n");
        exit(1);
    }

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    FD_SET(listen_socket, &master_fds);
    max_socket = listen_socket;

    while (TRUE) {
        read_fds = master_fds;

        retval = select(max_socket + 1, &read_fds, NULL, NULL, NULL);

        if (retval == -1) {
            printf("select failed\n");
            exit(1);
        }

        for (int i = 0; i <= max_socket; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == listen_socket) {
                    addrlen = sizeof(client_addr);
                    new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

                    if (new_socket == -1) {
                        printf("accept failed\n");
                        exit(1);
                    }

                    FD_SET(new_socket, &master_fds);
                    max_socket = new_socket;

                    printf("New connection on socket %d\n", new_socket);

                } else {
                    if (FD_ISSET(i, &master_fds)) {
                        retval = recv(i, buffer, MAX_REQUEST_LENGTH, 0);

                        if (retval <= 0) {
                            close(i);
                            FD_CLR(i, &master_fds);
                            printf("Connection closed on socket %d\n", i);
                        } else {
                            printf("Received %d bytes on socket %d\n", retval, i);
                            send(i, buffer, retval, 0);
                        }
                    }
                }
            }
        }
    }

    return 0;
}