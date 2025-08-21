//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define max_clients 10
#define BUFFER_SIZE 1024

int client_sockets[max_clients];
pthread_mutex_t lock;

void *handle_client(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(client_socket, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0';

        pthread_mutex_lock(&lock);
        for (int i = 0; i < max_clients; i++) {
            if (client_sockets[i] != 0 && client_sockets[i] != client_socket) {
                write(client_sockets[i], buffer, bytes_read);
            }
        }
        pthread_mutex_unlock(&lock);
    }

    close(client_socket);
    pthread_exit(NULL);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    pthread_t tid;

    // Initialize client sockets
    memset(client_sockets, 0, sizeof(client_sockets));
    pthread_mutex_init(&lock, NULL);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, max_clients) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server started at port %d...\n", PORT);
    
    while (1) {
        // Accept client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        // Add to client sockets
        pthread_mutex_lock(&lock);
        for (int i = 0; i < max_clients; i++) {
            if (client_sockets[i] == 0) {
                client_sockets[i] = client_socket;
                break;
            }
        }
        pthread_mutex_unlock(&lock);

        // Create a new thread for the client
        pthread_create(&tid, NULL, handle_client, (void *)&client_socket);
        pthread_detach(tid);
    }

    close(server_socket);
    pthread_mutex_destroy(&lock);
    return 0;
}