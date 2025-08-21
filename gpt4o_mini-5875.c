//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

char *welcome_message = "🌼 Welcome to the Chat Room! 🌼\n";
int clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg);
void broadcast_message(char *message, int sender_socket);
void remove_client(int socket);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create the socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("🛑 Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("😊 Server socket created successfully!\n");

    // Set up the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("🛑 Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("✨ Server bound to port %d successfully!\n", PORT);

    // Start listening for clients
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("🛑 Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("🥳 Server is listening for clients!\n");

    // Accept clients
    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
            perror("🛑 Accept failed");
            continue;
        }
        
        // Add the new client to the clients array
        clients[num_clients++] = client_socket;
        printf("🎉 New client connected!\n");

        // Send welcome message
        send(client_socket, welcome_message, strlen(welcome_message), 0);

        // Create a thread for each client
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void*)&client_socket);
    }

    // Clean-up (unreachable in this code but good programming practice)
    close(server_socket);
    return 0;
}

void *handle_client(void *arg) {
    int client_socket = *(int*)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received message
        printf("📩 Received: %s\n", buffer);
        broadcast_message(buffer, client_socket);
    }

    // Remove client if connection is closed
    if (bytes_read == 0) {
        printf("😢 Client disconnected!\n");
        remove_client(client_socket);
    } else {
        perror("🛑 Receive failed");
    }

    close(client_socket);
    return NULL;
}

void broadcast_message(char *message, int sender_socket) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i] != sender_socket) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

void remove_client(int socket) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i] == socket) {
            clients[i] = clients[num_clients - 1]; // Replace with last client
            num_clients--;
            break;
        }
    }
}