//Falcon-180B DATASET v1.0 Category: System administration ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10
#define PORT 8080

int main() {
    int server_socket, client_socket, new_socket, max_socket, client_length, bytes_received, i, status;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    fd_set master_fds, read_fds;

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_SET(server_socket, &master_fds);
    max_socket = server_socket;

    while (1) {
        read_fds = master_fds;
        if (select(max_socket + 1, &read_fds, NULL, NULL, NULL) == -1) {
            printf("Error with select\n");
            exit(1);
        }

        for (i = 0; i <= max_socket; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == server_socket) {
                    client_length = sizeof(client_addr);
                    new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_length);
                    if (new_socket == -1) {
                        printf("Error accepting connection\n");
                        exit(1);
                    }
                    FD_SET(new_socket, &master_fds);
                    if (new_socket > max_socket) {
                        max_socket = new_socket;
                    }
                    printf("New client connected with socket %d\n", new_socket);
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