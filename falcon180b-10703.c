//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdbool.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, MAX_CLIENTS);

    printf("Server started on port %d\n", PORT);

    fd_set master_fds, read_fds;
    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    FD_SET(server_socket, &master_fds);
    int max_fd = server_socket;

    while (1) {
        read_fds = master_fds;
        int activity = select(max_fd + 1, &read_fds, NULL, NULL, NULL);

        if (activity == -1) {
            printf("Error with select()\n");
            exit(1);
        }

        if (FD_ISSET(server_socket, &read_fds)) {
            int client_socket = accept(server_socket, NULL, NULL);

            if (client_socket == -1) {
                printf("Error with accept()\n");
                exit(1);
            }

            FD_SET(client_socket, &master_fds);
            max_fd = max_fd > client_socket? max_fd : client_socket;

            printf("Client connected with socket fd %d\n", client_socket);
        }

        for (int i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                char buffer[BUFFER_SIZE];
                int bytes_received = recv(i, buffer, BUFFER_SIZE, 0);

                if (bytes_received <= 0) {
                    if (bytes_received == 0) {
                        printf("Client disconnected with socket fd %d\n", i);
                    } else {
                        printf("Error with recv()\n");
                    }

                    close(i);
                    FD_CLR(i, &master_fds);

                    if (i == server_socket) {
                        continue;
                    }
                }

                printf("Bytes received on socket fd %d: %s\n", i, buffer);
            }
        }
    }

    return 0;
}