//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: minimalist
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
    int server_socket, client_socket, client_socket_id;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int max_fd;
    fd_set master_fd_set, read_fd_set;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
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

    FD_ZERO(&master_fd_set);
    FD_ZERO(&read_fd_set);

    FD_SET(server_socket, &master_fd_set);
    max_fd = server_socket;

    while (1) {
        read_fd_set = master_fd_set;

        if (select(max_fd + 1, &read_fd_set, NULL, NULL, NULL) < 0) {
            printf("Error selecting sockets\n");
            exit(1);
        }

        for (int i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_fd_set)) {
                if (i == server_socket) {
                    if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
                        printf("Error accepting connection\n");
                        exit(1);
                    }

                    FD_SET(client_socket, &master_fd_set);
                    max_fd = client_socket;

                    printf("Client connected on socket %d\n", client_socket);
                } else {
                    bytes_received = recv(i, buffer, BUFFER_SIZE, 0);

                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &master_fd_set);

                        printf("Client disconnected on socket %d\n", i);
                    } else {
                        buffer[bytes_received] = '\0';
                        printf("Received message on socket %d: %s\n", i, buffer);
                    }
                }
            }
        }
    }

    return 0;
}