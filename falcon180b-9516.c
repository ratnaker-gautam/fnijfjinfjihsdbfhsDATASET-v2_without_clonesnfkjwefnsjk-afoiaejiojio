//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int opt = 1, addrlen = sizeof(struct sockaddr_in);
    char buffer[BUFFER_SIZE];
    int max_fd, master_socket = -1;
    fd_set read_fds;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Bind socket to address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    FD_ZERO(&read_fds);
    FD_SET(server_socket, &read_fds);
    max_fd = server_socket;

    // Accept incoming connections and handle requests
    while (1) {
        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        for (int i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == server_socket) {
                    // Accept new connection
                    if ((client_socket[master_socket] = accept(server_socket, (struct sockaddr *)&client_addr[master_socket], &addrlen)) == -1) {
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }
                    printf("New client connected: %s:%d\n", inet_ntoa(client_addr[master_socket].sin_addr), ntohs(client_addr[master_socket].sin_port));
                    FD_SET(client_socket[master_socket], &read_fds);
                    max_fd = max_fd > client_socket[master_socket]? max_fd : client_socket[master_socket];
                    master_socket++;
                } else {
                    // Handle request from existing client
                    int bytes_received = recv(i, buffer, BUFFER_SIZE, 0);

                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &read_fds);
                        printf("Client disconnected: %d\n", i);
                        continue;
                    }

                    // Echo received message back to client
                    send(i, buffer, bytes_received, 0);
                }
            }
        }
    }

    return 0;
}