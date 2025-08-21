//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define BUFFER_SIZE 1024

// Struct to hold client details
typedef struct {
    int sockfd;
    struct sockaddr_in address;
    int addr_len;
    int client_id;
} client_t;

// Global array to hold all client sockets
client_t *clients[MAX_CLIENTS];
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to handle communication with clients
void *handle_client(void *arg) {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    client_t *cli = (client_t *)arg;

    // Receive messages from the client
    while ((bytes_read = recv(cli->sockfd, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received string
        printf("Client %d: %s", cli->client_id, buffer);
        
        // Broadcast incoming message to all clients
        pthread_mutex_lock(&clients_mutex);
        for (int i = 0; i < MAX_CLIENTS; ++i) {
            if (clients[i] != NULL && clients[i]->sockfd != cli->sockfd) {
                send(clients[i]->sockfd, buffer, bytes_read, 0);
            }
        }
        pthread_mutex_unlock(&clients_mutex);
    }

    // Remove client from list and close socket after disconnection
    close(cli->sockfd);
    pthread_mutex_lock(&clients_mutex);
    clients[cli->client_id] = NULL;
    pthread_mutex_unlock(&clients_mutex);
    free(cli);
    return NULL;
}

// Function to accept incoming connections
void *accept_connections(void *arg) {
    int server_sockfd = *(int *)arg;
    int client_sockfd;
    struct sockaddr_in client_address;
    socklen_t client_addr_len = sizeof(client_address);
    
    while (1) {
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_address, &client_addr_len);
        if (client_sockfd < 0) {
            perror("Accept failed");
            continue;
        }

        // Create a new client structure
        client_t *cli = malloc(sizeof(client_t));
        cli->sockfd = client_sockfd;
        cli->address = client_address;
        cli->addr_len = client_addr_len;

        // Find a free slot for the new client
        pthread_mutex_lock(&clients_mutex);
        for (int i = 0; i < MAX_CLIENTS; ++i) {
            if (clients[i] == NULL) {
                clients[i] = cli;
                cli->client_id = i;
                pthread_t tid;
                pthread_create(&tid, NULL, handle_client, (void *)cli);
                printf("Client %d connected\n", cli->client_id);
                break;
            }
        }
        pthread_mutex_unlock(&clients_mutex);
    }
}

int main() {
    int server_sockfd;
    struct sockaddr_in server_address;

    // Initialize server socket
    if ((server_sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        close(server_sockfd);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_sockfd, 3) < 0) {
        perror("Listen failed");
        close(server_sockfd);
        exit(EXIT_FAILURE);
    }

    // Initialize clients array to NULL
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i] = NULL;
    }

    // Create a thread to accept connections
    pthread_t tid;
    pthread_create(&tid, NULL, accept_connections, (void *)&server_sockfd);

    // Main thread can perform other tasks, if needed
    while (1) {
        sleep(1);
    }

    // Close resources
    close(server_sockfd);
    return 0;
}