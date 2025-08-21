//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void *handle_client(void *arg);
void broadcast_message(char *message, int sender_socket);

int client_sockets[MAX_CLIENTS];
int client_count = 0;

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for clients
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    printf("Chat server is running on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))<0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        
        // Add new socket to the list of sockets
        if (client_count < MAX_CLIENTS) {
            client_sockets[client_count++] = new_socket;
            printf("New client connected: socket %d\n", new_socket);

            // Create a thread for the new client
            pthread_t tid;
            if (pthread_create(&tid, NULL, handle_client, (void*)(intptr_t)new_socket) != 0) {
                perror("Thread creation failed");
                exit(EXIT_FAILURE);
            }
        } else {
            printf("Maximum clients connected. Rejecting new client.\n");
            close(new_socket);
        }
    }

    return 0;
}

void *handle_client(void *arg) {
    int client_socket = (int)(intptr_t)arg;
    char buffer[BUFFER_SIZE];
    int n;

    while ((n = read(client_socket, buffer, sizeof(buffer)-1)) > 0) {
        buffer[n] = '\0'; // Null-terminate string
        printf("Client [%d]: %s", client_socket, buffer);
        broadcast_message(buffer, client_socket);
    }

    // Client disconnected
    close(client_socket);
    printf("Client %d disconnected.\n", client_socket);
    // Remove the socket from the client list
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == client_socket) {
            client_sockets[i] = client_sockets[--client_count];
            break;
        }
    }

    return NULL;
}

void broadcast_message(char *message, int sender_socket) {
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] != sender_socket) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
}