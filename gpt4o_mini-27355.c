//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

int client_sockets[MAX_CLIENTS];
int client_count = 0;
pthread_mutex_t clients_lock;

void *handle_client(void *arg) {
    int client_socket = *((int *)arg);
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        bytes_read = read(client_socket, buffer, sizeof(buffer));

        if (bytes_read <= 0) {
            printf("A wandering soul has left the chat...\n");
            break;
        }

        // Broadcast the message to other clients
        pthread_mutex_lock(&clients_lock);
        for (int i = 0; i < client_count; i++) {
            if (client_sockets[i] != client_socket) {
                write(client_sockets[i], buffer, bytes_read);
            }
        }
        pthread_mutex_unlock(&clients_lock);
    }

    close(client_socket);
    pthread_mutex_lock(&clients_lock);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == client_socket) {
            client_sockets[i] = client_sockets[client_count - 1];
            client_count--;
            break;
        }
    }
    pthread_mutex_unlock(&clients_lock);
    return NULL;
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    pthread_t tid;
    
    // Initialize the mystical realm
    pthread_mutex_init(&clients_lock, NULL);
    printf("Welcome to the Enchanted Chat Realm!\n");

    // Create a socket, like opening the gate to the kingdom
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket, the portals are closing!");
        return 1;
    }

    // Setting up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the mythical port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed, something is awry!");
        return 1;
    }

    // Listening for incoming companions
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listening failed, the echoes of despair arise!");
        return 1;
    }

    printf("The gates are open and the realm is free for chatting!\n");

    // Main loop to accept new clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Failed to accept a new traveler, the shadows loom!");
            continue;
        }

        pthread_mutex_lock(&clients_lock);
        if (client_count < MAX_CLIENTS) {
            client_sockets[client_count++] = client_socket;
            printf("A new traveler has entered the realm!\n");
            pthread_create(&tid, NULL, handle_client, (void *)&client_socket);
        } else {
            printf("Too many travelers in the realm, one must leave...\n");
            close(client_socket);
        }
        pthread_mutex_unlock(&clients_lock);
    }

    close(server_socket);
    pthread_mutex_destroy(&clients_lock);
    return 0;
}