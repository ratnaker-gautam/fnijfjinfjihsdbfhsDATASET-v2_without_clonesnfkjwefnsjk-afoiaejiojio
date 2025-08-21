//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define BUFFER_SIZE 1024

typedef struct {
    int socket;
    struct sockaddr_in addr;
    int addr_len;
} client_t;

void* handle_client(void* arg) {
    client_t* client = (client_t*)arg;
    char buffer[BUFFER_SIZE];
    int messages_received = 0;

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int receive = recv(client->socket, buffer, BUFFER_SIZE - 1, 0);
        if (receive <= 0) {
            break;
        }

        messages_received++;
        printf("Received from client: %sMessage Count: %d\n", buffer, messages_received);
        send(client->socket, buffer, receive, 0); // Echo back the message
    }

    printf("Client disconnected: %s\n", inet_ntoa(client->addr.sin_addr));
    close(client->socket);
    free(client);
    return NULL;
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    pthread_t thread_id;

    // Create Socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket Creation Failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind Failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen Failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        // Accept a new client connection
        client_t* client = malloc(sizeof(client_t));
        if (!client) {
            perror("Failed to allocate memory for client");
            continue;
        }

        client->addr_len = sizeof(client->addr);
        client_socket = accept(server_socket, (struct sockaddr*)&client->addr, &client->addr_len);
        
        if (client_socket < 0) {
            perror("Accept Failed");
            free(client);
            continue;
        }

        client->socket = client_socket;
        printf("Client connected: %s\n", inet_ntoa(client->addr.sin_addr));

        // Create a new thread for the client
        if (pthread_create(&thread_id, NULL, handle_client, (void*)client) != 0) {
            perror("Failed to create thread");
            close(client_socket);
            free(client);
        } else {
            pthread_detach(thread_id); // Detach thread to prevent memory leak
        }
    }

    close(server_socket);
    return 0;
}