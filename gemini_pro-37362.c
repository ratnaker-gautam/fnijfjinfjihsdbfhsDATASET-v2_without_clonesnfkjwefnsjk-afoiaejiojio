//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MESSAGE_LEN 1024

typedef struct client_info {
    int socket_fd;
    char username[32];
} client_info_t;

client_info_t clients[MAX_CLIENTS];
int num_clients = 0;
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

void handle_client(void *arg) {
    int socket_fd = *(int *)arg;
    char buffer[MAX_MESSAGE_LEN];

    // Receive username
    int bytes_received = recv(socket_fd, buffer, sizeof(buffer), 0);
    if (bytes_received <= 0) {
        perror("recv");
        close(socket_fd);
        pthread_exit(NULL);
    }

    // Store username
    pthread_mutex_lock(&clients_mutex);
    strcpy(clients[num_clients].username, buffer);
    clients[num_clients].socket_fd = socket_fd;
    num_clients++;
    pthread_mutex_unlock(&clients_mutex);
    
    // Send welcome message
    sprintf(buffer, "Welcome to the chat server, %s!\n", clients[num_clients].username);
    send(socket_fd, buffer, strlen(buffer), 0);

    // Chat loop
    while (1) {
        // Receive message
        bytes_received = recv(socket_fd, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            perror("recv");
            close(socket_fd);
            pthread_exit(NULL);
        }

        // Process message
        if (strcmp(buffer, "/quit") == 0) {
            // Client wants to quit
            close(socket_fd);
            pthread_mutex_lock(&clients_mutex);
            num_clients--;
            pthread_mutex_unlock(&clients_mutex);
            break;
        } else {
            // Send message to other clients
            pthread_mutex_lock(&clients_mutex);
            for (int i = 0; i < num_clients; i++) {
                if (clients[i].socket_fd != socket_fd) {
                    sprintf(buffer, "%s: %s", clients[num_clients].username, buffer);
                    send(clients[i].socket_fd, buffer, strlen(buffer), 0);
                }
            }
            pthread_mutex_unlock(&clients_mutex);
        }
    }
}

int main() {
    int server_socket_fd, new_socket_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    pthread_t tid;

    // Create server socket
    server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind server socket to address
    if (bind(server_socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(server_socket_fd);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        close(server_socket_fd);
        return EXIT_FAILURE;
    }

    // Accept incoming connections in a loop
    while (1) {
        client_addr_len = sizeof(client_addr);
        new_socket_fd = accept(server_socket_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (new_socket_fd == -1) {
            perror("accept");
            continue;
        }

        // Create a new thread to handle the client
        if (pthread_create(&tid, NULL, (void *)handle_client, &new_socket_fd) != 0) {
            perror("pthread_create");
            close(new_socket_fd);
            continue;
        }
    }

    // Close server socket
    close(server_socket_fd);

    return EXIT_SUCCESS;
}