//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void *client_handler(void *arg);
void show_welcome_message(int client_socket);
void send_to_all_clients(char *message, int exclude_sock);

pthread_mutex_t clients_mutex;
int client_sockets[MAX_CLIENTS];
int current_clients = 0;

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Oops! Unable to create socket. Did you lose your magic wand?\n");
        exit(EXIT_FAILURE);
    }

    // Bind the socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Binding failed! Did you leave a sock in the dryer?\n");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_socket, MAX_CLIENTS);
    printf("📡 Chat server is ready to make new friends on port %d!\n", PORT);

    // Initialize mutex
    pthread_mutex_init(&clients_mutex, NULL);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            printf("Whoops! Connection failed! Did the internet go on a coffee break?\n");
            continue;
        }

        printf("🧑‍🤝‍🧑 A new friend just joined us! (Socket: %d)\n", client_socket);
        pthread_mutex_lock(&clients_mutex);
        if (current_clients < MAX_CLIENTS) {
            client_sockets[current_clients++] = client_socket;
            pthread_t tid;
            pthread_create(&tid, NULL, client_handler, (void *)&client_socket);
        } else {
            printf("😢 No room for more friendships! Sending the new friend away...\n");
            close(client_socket);
        }
        pthread_mutex_unlock(&clients_mutex);
    }

    // Cleanup
    pthread_mutex_destroy(&clients_mutex);
    close(server_socket);
    return 0;
}

void *client_handler(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[BUFFER_SIZE];
    
    show_welcome_message(client_socket);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int read_size = recv(client_socket, buffer, sizeof(buffer), 0);
        if (read_size <= 0) {
            printf("😢 Our friend went offline! (Socket: %d)\n", client_socket);
            break;
        }

        printf("📬 Message received from (Socket: %d): %s", client_socket, buffer);
        send_to_all_clients(buffer, client_socket);
    }

    // Clean up when client leaves
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < current_clients; i++) {
        if (client_sockets[i] == client_socket) {
            client_sockets[i] = client_sockets[current_clients - 1];
            current_clients--;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);
    close(client_socket);
    return NULL;
}

void show_welcome_message(int client_socket) {
    char *message = "🎉 Welcome to the Chat Server! Say something funny!\n";
    send(client_socket, message, strlen(message), 0);
}

void send_to_all_clients(char *message, int exclude_sock) {
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < current_clients; i++) {
        if (client_sockets[i] != exclude_sock) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}