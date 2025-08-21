//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BACKLOG 5
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    while (1) {
        // Receive message from client
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received < 0) {
            perror("recv");
            close(client_socket);
            return;
        } else if (bytes_received == 0) {
            printf("Client disconnected\n");
            close(client_socket);
            return;
        }

        // Process message
        printf("Received message from client: %s\n", buffer);
        if (strcmp(buffer, "EXIT") == 0) {
            // Client wants to leave the chat
            printf("Client requested to leave the chat\n");
            close(client_socket);
            return;
        }

        // Send message back to client
        char response[BUFFER_SIZE];
        memset(response, 0, BUFFER_SIZE);
        sprintf(response, "You said: %s", buffer);
        int bytes_sent = send(client_socket, response, BUFFER_SIZE, 0);
        if (bytes_sent < 0) {
            perror("send");
            close(client_socket);
            return;
        }
    }
}

int main() {
    // Create a server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set server socket options
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Bind server socket to an address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(6969);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address))) {
        perror("bind");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG)) {
        perror("listen");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Main loop: accept incoming connections and handle clients
    fd_set master_set;
    fd_set read_set;
    FD_ZERO(&master_set);
    FD_ZERO(&read_set);
    FD_SET(server_socket, &master_set);
    int max_fd = server_socket;
    while (1) {
        // Copy master set to read set
        read_set = master_set;

        // Select for ready sockets
        if (select(max_fd + 1, &read_set, NULL, NULL, NULL) < 0) {
            perror("select");
            close(server_socket);
            return EXIT_FAILURE;
        }

        // Handle ready sockets
        for (int i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_set)) {
                if (i == server_socket) {
                    // New connection: accept it and add it to master set
                    int client_socket = accept(server_socket, NULL, NULL);
                    if (client_socket < 0) {
                        perror("accept");
                        close(server_socket);
                        return EXIT_FAILURE;
                    }
                    if (client_socket > max_fd) {
                        max_fd = client_socket;
                    }
                    FD_SET(client_socket, &master_set);
                } else {
                    // Existing connection: handle it
                    handle_client(i);
                }
            }
        }
    }

    // Close server socket
    close(server_socket);

    return EXIT_SUCCESS;
}