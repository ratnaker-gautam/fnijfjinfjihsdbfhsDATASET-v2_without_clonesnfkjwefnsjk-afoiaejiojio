//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <fcntl.h>

#define PORT 8888
#define BUFFER_SIZE 1024
#define CLIENT_LIMIT 100

void broadcast_message(int sender_socket, char *message, int client_sockets[], int client_count) {
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] != 0 && client_sockets[i] != sender_socket) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
}

int main() {
    int server_socket, new_socket, client_sockets[CLIENT_LIMIT], client_count = 0;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[BUFFER_SIZE];
    
    // Initialize client socket array
    for (int i = 0; i < CLIENT_LIMIT; i++) {
        client_sockets[i] = 0;
    }

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (new_socket < 0) {
            perror("Connection accept failed");
            continue;
        }

        printf("New connection established\n");

        // Add new socket to client sockets array
        client_sockets[client_count] = new_socket;
        client_count++;

        if (fork() == 0) {
            close(server_socket);
            while (1) {
                int read_size = recv(new_socket, buffer, BUFFER_SIZE, 0);
                if (read_size > 0) {
                    buffer[read_size] = '\0'; // Null terminate the string
                    printf("Received: %s\n", buffer);
                    broadcast_message(new_socket, buffer, client_sockets, client_count);
                } else {
                    break;
                }
            }
            close(new_socket);
            exit(0);
        } else {
            close(new_socket);
        }
    }

    close(server_socket);
    return 0;
}