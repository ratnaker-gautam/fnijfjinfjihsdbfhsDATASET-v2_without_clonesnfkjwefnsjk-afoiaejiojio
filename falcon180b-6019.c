//Falcon-180B DATASET v1.0 Category: Firewall ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CONNECTIONS 100
#define BUFFER_SIZE 1024

int main() {
    int master_socket, client_socket, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int max_fds, active_fds, i, new_socket, read_bytes;
    fd_set master_fds, read_fds;

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    master_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (master_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(master_socket, MAX_CONNECTIONS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_ZERO(&master_fds);
    FD_SET(master_socket, &master_fds);

    max_fds = master_socket;

    while (1) {
        read_fds = master_fds;
        active_fds = select(max_fds + 1, &read_fds, NULL, NULL, NULL);

        for (i = 0; i <= max_fds; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == master_socket) {
                    addrlen = sizeof(client_addr);
                    new_socket = accept(master_socket, (struct sockaddr *)&client_addr, &addrlen);

                    if (new_socket!= -1) {
                        FD_SET(new_socket, &master_fds);
                        max_fds = (new_socket > max_fds)? new_socket : max_fds;
                    } else {
                        printf("Error accepting connection\n");
                    }
                } else {
                    read_bytes = recv(i, buffer, BUFFER_SIZE, 0);

                    if (read_bytes <= 0) {
                        close(i);
                        FD_CLR(i, &master_fds);
                    } else {
                        send(i, buffer, read_bytes, 0);
                    }
                }
            }
        }
    }

    return 0;
}