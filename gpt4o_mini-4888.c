//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 8888
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read message from the client
    if ((bytes_read = read(client_socket, buffer, sizeof(buffer) - 1)) <= 0) {
        if (bytes_read == 0) {
            printf("Client disconnected.\n");
        } else {
            perror("read error");
        }
        close(client_socket);
        return;
    }

    buffer[bytes_read] = '\0';  // Null-terminate the received string
    printf("Received from client: %s\n", buffer);

    // Echo the message back to the client
    if (write(client_socket, buffer, bytes_read) < 0) {
        perror("write error");
    }
}

int main() {
    int server_socket, client_socket, opt = 1;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    fd_set read_fds, active_fds;
    int max_sd, num_ready;
    int client_sockets[MAX_CLIENTS] = {0};

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for clients
    if (listen(server_socket, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    // Initialize active file descriptor set
    FD_ZERO(&active_fds);
    FD_SET(server_socket, &active_fds);
    max_sd = server_socket;

    while (1) {
        read_fds = active_fds; // Copy active set into read_fds for select()
        num_ready = select(max_sd + 1, &read_fds, NULL, NULL, NULL);

        if (num_ready < 0) {
            perror("select error");
            break;
        }

        // Check for new connections on the server socket
        if (FD_ISSET(server_socket, &read_fds)) {
            if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
                perror("accept failed");
                continue;
            }

            printf("New client connected: socket fd %d\n", client_socket);

            // Add the new client socket to the active set
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_sockets[i] == 0) {
                    client_sockets[i] = client_socket;
                    break;
                }
            }

            FD_SET(client_socket, &active_fds);
            if (client_socket > max_sd) {
                max_sd = client_socket;
            }
        }

        // Handle input from the connected clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] > 0 && FD_ISSET(client_sockets[i], &read_fds)) {
                handle_client(client_sockets[i]);
                FD_CLR(client_sockets[i], &active_fds);
                client_sockets[i] = 0; // Reset the socket
            }
        }
    }

    // Clean up
    close(server_socket);
    return 0;
}