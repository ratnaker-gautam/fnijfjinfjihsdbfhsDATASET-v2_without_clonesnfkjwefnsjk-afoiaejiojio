//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10
#define NAME_SIZE 50

typedef struct {
    int socket;
    char name[NAME_SIZE];
} Client;

Client clients[MAX_CLIENTS];
int client_count = 0;

void *handle_client(void *arg);
void broadcast_message(const char *message, int sender_socket);
void add_client(int client_socket, const char *client_name);
void remove_client(int client_socket);

// Entry point
int main() {
    int server_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket.");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed.");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listening failed.");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Cyberpunk Chat Server initiated. Waiting for clients...\n");

    while (1) {
        int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Failed to accept client.");
            continue;
        }

        char client_name[NAME_SIZE];
        snprintf(client_name, NAME_SIZE, "Client-%d", client_socket);
        add_client(client_socket, client_name);

        printf("%s has connected.\n", client_name);

        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, (void *)(intptr_t)client_socket);
        pthread_detach(thread);
    }

    close(server_socket);
    return 0;
}

void *handle_client(void *arg) {
    int client_socket = (intptr_t)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received string
        printf("Message received: %s\n", buffer);
        broadcast_message(buffer, client_socket);
        memset(buffer, 0, BUFFER_SIZE);
    }

    remove_client(client_socket);
    return NULL;
}

void broadcast_message(const char *message, int sender_socket) {
    char formatted_message[BUFFER_SIZE + NAME_SIZE];
    
    snprintf(formatted_message, sizeof(formatted_message), "[Broadcast]: %s", message);
    for (int i = 0; i < client_count; i++) {
        if (clients[i].socket != sender_socket) {
            send(clients[i].socket, formatted_message, strlen(formatted_message), 0);
        }
    }
}

void add_client(int client_socket, const char *client_name) {
    if (client_count < MAX_CLIENTS) {
        clients[client_count].socket = client_socket;
        strncpy(clients[client_count].name, client_name, NAME_SIZE);
        client_count++;
    } else {
        printf("Max clients reached. Rejecting client %s.\n", client_name);
        close(client_socket);
    }
}

void remove_client(int client_socket) {
    for (int i = 0; i < client_count; i++) {
        if (clients[i].socket == client_socket) {
            printf("%s has disconnected.\n", clients[i].name);
            close(client_socket);
            clients[i] = clients[client_count - 1]; // Move the last client to the current spot
            client_count--;
            break;
        }
    }
}