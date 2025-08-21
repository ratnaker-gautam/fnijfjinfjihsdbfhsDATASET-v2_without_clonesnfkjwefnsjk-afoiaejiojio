//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUF_SIZE 1024
#define MAX_CLIENTS 10

// Global variables
int client_sockets[MAX_CLIENTS];
int client_count = 0;
pthread_mutex_t lock;

// Function to handle communication with clients
void *handle_client(void *arg) {
    int client_sock = *(int *)arg;
    char buffer[BUF_SIZE];
    int bytes_read;

    // Display a welcome message to the client
    char *welcome_msg = "Welcome to the Visionary Chat Server! Type 'exit' to disconnect.\n";
    send(client_sock, welcome_msg, strlen(welcome_msg), 0);
    
    while ((bytes_read = recv(client_sock, buffer, BUF_SIZE, 0)) > 0) {
        buffer[bytes_read] = '\0';
        
        // Check for 'exit' command
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Client disconnected.\n");
            break;
        }
        
        // Broadcast the message to all clients
        pthread_mutex_lock(&lock);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] != 0 && client_sockets[i] != client_sock) {
                send(client_sockets[i], buffer, bytes_read, 0);
            }
        }
        pthread_mutex_unlock(&lock);
    }

    close(client_sock);
    // Remove the client socket from the list
    pthread_mutex_lock(&lock);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_sockets[i] == client_sock) {
            client_sockets[i] = 0;
            client_count--;
            break;
        }
    }
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

// Main function
int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    // Initialize mutex
    pthread_mutex_init(&lock, NULL);
    
    // Create the socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Configure server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_sock, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }
    
    printf("Visionary Chat Server is running on port %d...\n", PORT);
    
    while (1) {
        // Accept new client connections
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }
        
        // Add the new client socket
        pthread_mutex_lock(&lock);
        if (client_count < MAX_CLIENTS) {
            client_sockets[client_count++] = client_sock;
            pthread_t tid;
            pthread_create(&tid, NULL, handle_client, (void *)&client_sock);
        } else {
            char *full_msg = "Server is full, try again later.\n";
            send(client_sock, full_msg, strlen(full_msg), 0);
            close(client_sock);
            printf("Client rejected, server is full.\n");
        }
        pthread_mutex_unlock(&lock);
    }
    
    // Cleanup
    close(server_sock);
    pthread_mutex_destroy(&lock);
    printf("Server shutting down...\n");

    return 0;
}