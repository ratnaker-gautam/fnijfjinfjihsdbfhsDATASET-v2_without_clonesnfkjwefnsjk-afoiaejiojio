//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: systematic
// chat_server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define BUFFER_SIZE 1024

void handle_client_message(int client_socket, fd_set *active_fds) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_socket, buffer, sizeof(buffer));
    if (bytes_read <= 0) {
        close(client_socket);
        FD_CLR(client_socket, active_fds);
    } else {
        buffer[bytes_read] = '\0';
        printf("Client [%d]: %s", client_socket, buffer);
        // Echo message back to client
        write(client_socket, buffer, bytes_read);
    }
}

int main() {
    int server_socket, client_socket, max_sd, sd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    int client_sockets[MAX_CLIENTS];
    fd_set active_fds, read_fds;

    // Initialize client sockets to 0 (not connected)
    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = 0;
    }

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for clients
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    // Initialize the set of active sockets
    FD_ZERO(&active_fds);
    FD_SET(server_socket, &active_fds);
    max_sd = server_socket;

    while (1) {
        read_fds = active_fds; // Make a copy of the active set
        // Wait for activity on sockets
        if (select(max_sd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            perror("Select Error");
            exit(EXIT_FAILURE);
        }

        // Check if there is activity on the server socket
        if (FD_ISSET(server_socket, &read_fds)) {
            if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
                perror("Accept failed");
                exit(EXIT_FAILURE);
            }
            printf("New client connected: %d\n", client_socket);
            // Add new socket to array
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_sockets[i] == 0) {
                    client_sockets[i] = client_socket;
                    break;
                }
            }
            // Add new socket to the set of active sockets
            FD_SET(client_socket, &active_fds);
            if (client_socket > max_sd) {
                max_sd = client_socket;
            }
        }

        // Handle I/O on all active sockets
        for (int i = 0; i < MAX_CLIENTS; i++) {
            sd = client_sockets[i];
            if (FD_ISSET(sd, &read_fds)) {
                handle_client_message(sd, &active_fds);
            }
        }
    }

    return 0;
}