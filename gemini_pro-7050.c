//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

// Client structure
typedef struct client {
    int fd;
    char name[32];
    char ip[16];
    int port;
} client_t;

// Server structure
typedef struct server {
    int fd;
    struct sockaddr_in addr;
    client_t clients[MAX_CLIENTS];
    int num_clients;
} server_t;

// Create a new server
server_t *server_new(int port) {
    server_t *server = (server_t *)malloc(sizeof(server_t));
    if (!server) {
        return NULL;
    }

    // Create a new socket
    server->fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->fd < 0) {
        free(server);
        return NULL;
    }

    // Set the server address
    server->addr.sin_family = AF_INET;
    server->addr.sin_addr.s_addr = INADDR_ANY;
    server->addr.sin_port = htons(port);

    // Bind the socket to the server address
    if (bind(server->fd, (struct sockaddr *)&server->addr, sizeof(server->addr)) < 0) {
        close(server->fd);
        free(server);
        return NULL;
    }

    // Listen for incoming connections
    if (listen(server->fd, MAX_CLIENTS) < 0) {
        close(server->fd);
        free(server);
        return NULL;
    }

    // Initialize the client list
    server->num_clients = 0;
    for (int i = 0; i < MAX_CLIENTS; i++) {
        server->clients[i].fd = -1;
    }

    return server;
}

// Free the server
void server_free(server_t *server) {
    // Close the socket
    close(server->fd);

    // Free the client list
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->clients[i].fd != -1) {
            close(server->clients[i].fd);
        }
    }

    // Free the server
    free(server);
}

// Accept a new client connection
int server_accept_client(server_t *server) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Accept a new connection
    int client_fd = accept(server->fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_fd < 0) {
        return -1;
    }

    // Get the client's IP address and port
    char *client_ip = inet_ntoa(client_addr.sin_addr);
    int client_port = ntohs(client_addr.sin_port);

    // Add the client to the client list
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->clients[i].fd == -1) {
            server->clients[i].fd = client_fd;
            strcpy(server->clients[i].name, "Unknown");
            strcpy(server->clients[i].ip, client_ip);
            server->clients[i].port = client_port;
            server->num_clients++;
            return i;
        }
    }

    // No more clients can be added
    close(client_fd);
    return -1;
}

// Remove a client from the client list
void server_remove_client(server_t *server, int client_index) {
    // Close the client's socket
    close(server->clients[client_index].fd);

    // Remove the client from the client list
    server->clients[client_index].fd = -1;
    server->num_clients--;
}

// Send a message to all clients
void server_broadcast_message(server_t *server, char *message) {
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->clients[i].fd != -1) {
            send(server->clients[i].fd, message, strlen(message), 0);
        }
    }
}

// Handle a client's message
void server_handle_message(server_t *server, int client_index, char *message) {
    // Get the client's name
    char *client_name = server->clients[client_index].name;

    // Echo the message to the client
    char buffer[MAX_MSG_SIZE];
    snprintf(buffer, MAX_MSG_SIZE, "%s: %s", client_name, message);
    send(server->clients[client_index].fd, buffer, strlen(buffer), 0);

    // Broadcast the message to all other clients
    server_broadcast_message(server, buffer);
}

// Main loop
int server_main_loop(server_t *server) {
    fd_set read_fds;
    int max_fd = server->fd;

    while (1) {
        // Set the read file descriptor set
        FD_ZERO(&read_fds);
        FD_SET(server->fd, &read_fds);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (server->clients[i].fd != -1) {
                FD_SET(server->clients[i].fd, &read_fds);
                if (server->clients[i].fd > max_fd) {
                    max_fd = server->clients[i].fd;
                }
            }
        }

        // Wait for activity on any of the file descriptors
        int activity = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
        if (activity < 0) {
            if (errno == EINTR) {
                continue;
            } else {
                return -1;
            }
        }

        // Handle the server socket
        if (FD_ISSET(server->fd, &read_fds)) {
            int client_index = server_accept_client(server);
            if (client_index >= 0) {
                printf("New client connected: %s:%d\n", server->clients[client_index].ip, server->clients[client_index].port);
            } else {
                printf("Error accepting client\n");
            }
        }

        // Handle the client sockets
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (server->clients[i].fd != -1 && FD_ISSET(server->clients[i].fd, &read_fds)) {
                char buffer[MAX_MSG_SIZE];
                int n = recv(server->clients[i].fd, buffer, sizeof(buffer), 0);
                if (n <= 0) {
                    server_remove_client(server, i);
                    printf("Client disconnected: %s:%d\n", server->clients[i].ip, server->clients[i].port);
                } else {
                    server_handle_message(server, i, buffer);
                }
            }
        }
    }

    return 0;
}

// Main function
int main(int argc, char **argv) {
    // Create a new server
    server_t *server = server_new(5000);
    if (!server) {
        printf("Error creating server\n");
        return 1;
    }

    // Start the main loop
    int result = server_main_loop(server);
    if (result < 0) {
        printf("Error in main loop\n");
        server_free(server);
        return 1;
    }

    // Free the server
    server_free(server);

    return 0;
}