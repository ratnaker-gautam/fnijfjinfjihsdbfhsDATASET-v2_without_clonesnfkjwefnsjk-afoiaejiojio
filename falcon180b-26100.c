//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10

// Function to handle client requests
void handle_request(int client_socket) {
    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("Received message: %s\n", buffer);
        send(client_socket, "Server received your message\n", strlen("Server received your message\n"), 0);
    }
    close(client_socket);
}

// Function to create a socket
int create_socket() {
    int socket_fd;
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    return socket_fd;
}

// Function to set socket options
void set_socket_options(int socket_fd) {
    int opt = 1;
    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
}

// Function to bind socket to an address and port
void bind_socket(int socket_fd, struct sockaddr_in server_addr) {
    if (bind(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
}

// Function to listen for client connections
void listen_for_clients(int socket_fd) {
    if (listen(socket_fd, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
}

// Function to accept client connections
int accept_client(int socket_fd) {
    struct sockaddr_in client_addr;
    socklen_t addr_size = sizeof(client_addr);
    int client_socket = accept(socket_fd, (struct sockaddr*)&client_addr, &addr_size);
    if (client_socket < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    return client_socket;
}

int main() {
    int socket_fd, client_socket;

    // Create socket
    socket_fd = create_socket();

    // Set socket options
    set_socket_options(socket_fd);

    // Bind socket to address and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    bind_socket(socket_fd, server_addr);

    // Listen for client connections
    listen_for_clients(socket_fd);

    while (1) {
        // Accept client connection
        client_socket = accept_client(socket_fd);

        // Handle client request in a separate thread
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, (void*)handle_request, (void*)client_socket)!= 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}