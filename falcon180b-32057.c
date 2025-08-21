//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 50
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int listening_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    int opt = 1;

    char buffer[BUFFER_SIZE];
    int bytes_received;

    fd_set master_fds, read_fds;
    int max_fd;

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listening_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(listening_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting SO_REUSEADDR\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr))) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listening_socket, BACKLOG)) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_SET(listening_socket, &master_fds);
    max_fd = listening_socket;

    while (1) {
        read_fds = master_fds;
        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            printf("Error with select()\n");
            exit(1);
        }

        for (int i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == listening_socket) {
                    client_socket = accept(listening_socket, (struct sockaddr *)&client_addr, &addrlen);
                    if (client_socket == -1) {
                        printf("Error accepting connection\n");
                        exit(1);
                    }

                    FD_SET(client_socket, &master_fds);
                    max_fd = client_socket > max_fd? client_socket : max_fd;

                    printf("Client connected on socket %d\n", client_socket);
                } else {
                    bytes_received = recv(i, buffer, BUFFER_SIZE, 0);
                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &master_fds);
                        printf("Client disconnected on socket %d\n", i);
                    } else {
                        buffer[bytes_received] = '\0';
                        printf("Received message: %s", buffer);
                    }
                }
            }
        }
    }

    return 0;
}