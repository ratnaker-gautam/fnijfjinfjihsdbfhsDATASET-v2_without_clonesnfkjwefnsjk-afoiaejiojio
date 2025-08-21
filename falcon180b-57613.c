//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int opt = 1;
    int addrlen = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int max_fd, client_fd;
    fd_set master_fds, read_fds;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    FD_SET(server_socket, &master_fds);
    max_fd = server_socket;

    while (1) {
        read_fds = master_fds;

        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            printf("Error with select\n");
            exit(1);
        }

        for (int i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == server_socket) {
                    if ((client_socket[0] = accept(server_socket, (struct sockaddr *)&client_addr[0], &addrlen)) < 0) {
                        printf("Error accepting connection\n");
                        exit(1);
                    }

                    FD_SET(client_socket[0], &master_fds);
                    max_fd = client_socket[0];

                    printf("Client connected with IP %s and port %d\n", inet_ntoa(client_addr[0].sin_addr), ntohs(client_addr[0].sin_port));
                } else {
                    bytes_received = recv(i, buffer, BUFFER_SIZE, 0);

                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &master_fds);

                        printf("Client disconnected with socket %d\n", i);
                    } else {
                        buffer[bytes_received] = '\0';
                        printf("Received message from client: %s\n", buffer);
                    }
                }
            }
        }
    }

    return 0;
}