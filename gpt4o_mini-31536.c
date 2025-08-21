//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

void handle_sigint(int sig) {
    printf("\nServer shutting down...\n");
    exit(0);
}

void broadcast_message(char *message, int sender_fd, int *client_fds, int max_clients) {
    for (int i = 0; i < max_clients; i++) {
        if (client_fds[i] != -1 && client_fds[i] != sender_fd) {
            send(client_fds[i], message, strlen(message), 0);
        }
    }
}

int main() {
    int server_fd, new_socket, client_fds[MAX_CLIENTS];
    struct sockaddr_in address;
    int opt = 1, addrlen = sizeof(address);
    fd_set readfds;
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE + 50];

    // Initialize the client file descriptor array
    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_fds[i] = -1;
    }

    // Signal handling for graceful shutdown
    signal(SIGINT, handle_sigint);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options error");
        exit(EXIT_FAILURE);
    }

    // Define server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding error");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening error");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        // Clear the set of active sockets
        FD_ZERO(&readfds);
        FD_SET(server_fd, &readfds);
        int max_sd = server_fd;

        // Add all existing clients to the set
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_fds[i] != -1) {
                FD_SET(client_fds[i], &readfds);
                if (client_fds[i] > max_sd)
                    max_sd = client_fds[i];
            }
        }

        // Wait for activity on sockets
        int activity = select(max_sd + 1, &readfds, NULL, NULL, NULL);
        if (activity < 0) {
            perror("Select error");
            continue;
        }

        // Check if there is a new connection
        if (FD_ISSET(server_fd, &readfds)) {
            if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
                perror("Accept error");
                continue;
            }

            // Add new client to the array
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_fds[i] == -1) {
                    client_fds[i] = new_socket;
                    printf("New client connected: fd %d\n", new_socket);
                    break;
                }
            }

            snprintf(message, sizeof(message), "Client %d joined the chat.\n", new_socket);
            broadcast_message(message, new_socket, client_fds, MAX_CLIENTS);
        }

        // Check for existing clients sending messages
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (FD_ISSET(client_fds[i], &readfds)) {
                int valread = read(client_fds[i], buffer, sizeof(buffer) - 1);
                if (valread == 0) {
                    // Client disconnected
                    printf("Client disconnected: fd %d\n", client_fds[i]);
                    close(client_fds[i]);
                    client_fds[i] = -1;
                } else {
                    buffer[valread] = '\0';
                    snprintf(message, sizeof(message), "Client %d: %s", client_fds[i], buffer);
                    broadcast_message(message, client_fds[i], client_fds, MAX_CLIENTS);
                }
            }
        }
    }

    return 0;
}