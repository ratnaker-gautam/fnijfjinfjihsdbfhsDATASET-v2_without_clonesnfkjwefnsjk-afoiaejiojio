//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

int client_sockets[MAX_CLIENTS];
char *client_usernames[MAX_CLIENTS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to broadcast messages to all connected clients
void broadcast_message(char *message, int sender_socket) {
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_sockets[i] != 0 && client_sockets[i] != sender_socket) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
    pthread_mutex_unlock(&mutex);
}

// Function to handle communication with a connected client
void *client_handler(void *socket_desc) {
    int sock = *(int *)socket_desc;
    int idx = -1;
    char buffer[BUFFER_SIZE], username[50];

    // Get username from client
    recv(sock, username, sizeof(username), 0);
    if (username[0] == '\0') {
        snprintf(buffer, sizeof(buffer), "Invalid username. Disconnecting...\n");
        send(sock, buffer, strlen(buffer), 0);
        close(sock);
        return NULL;
    }

    // Store client socket and username
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_sockets[i] == 0) {
            client_sockets[i] = sock;
            client_usernames[i] = strdup(username);
            idx = i;
            break;
        }
    }
    pthread_mutex_unlock(&mutex);

    // Notify others about new connection
    snprintf(buffer, sizeof(buffer), "%s has joined the chat!\n", username);
    broadcast_message(buffer, sock);

    // Keep receiving messages from client
    while (recv(sock, buffer, sizeof(buffer), 0) > 0) {
        buffer[strcspn(buffer, "\n")] = 0;  // Remove newline
        snprintf(buffer, sizeof(buffer), "%s: %s\n", username, buffer);
        broadcast_message(buffer, sock);
    }

    // Handle client disconnection
    pthread_mutex_lock(&mutex);
    client_sockets[idx] = 0;
    free(client_usernames[idx]);
    client_usernames[idx] = NULL;
    pthread_mutex_unlock(&mutex);

    snprintf(buffer, sizeof(buffer), "%s has left the chat.\n", username);
    broadcast_message(buffer, sock);
    close(sock);
    return NULL;
}

// Main function to set up the server
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    pthread_t thread_id;

    // Initialize client_sockets
    memset(client_sockets, 0, sizeof(client_sockets));
    memset(client_usernames, 0, sizeof(client_usernames));

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    // Accept clients in a loop
    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Create a thread for each new client
        if (pthread_create(&thread_id, NULL, client_handler, (void *)&client_socket) != 0) {
            perror("Thread creation failed");
            close(client_socket);
        }
    }

    close(server_socket);
    return 0;
}