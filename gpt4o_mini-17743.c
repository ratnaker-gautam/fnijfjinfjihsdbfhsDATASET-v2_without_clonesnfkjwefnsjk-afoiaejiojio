//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 12345
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

typedef struct {
    int sockfd;
    struct sockaddr_in client_addr;
} client_t;

void *handle_client(void *arg) {
    client_t *client = (client_t *)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    printf("Client connected: %s:%d\n", 
        inet_ntoa(client->client_addr.sin_addr),
        ntohs(client->client_addr.sin_port));

    // Communication loop
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_read = read(client->sockfd, buffer, sizeof(buffer) - 1);
        if (bytes_read <= 0) {
            printf("Client disconnected: %s:%d\n", 
                inet_ntoa(client->client_addr.sin_addr),
                ntohs(client->client_addr.sin_port));
            break;
        }
        
        printf("Received from client: %s", buffer);

        // Simulate a scientific computation
        double result = 0.0;
        for (int i = 0; i < bytes_read; i++) {
            result += buffer[i]; // Simple summation of ASCII values
        }

        // Prepare the result to send back
        snprintf(buffer, BUFFER_SIZE, "Computed result: %.2f\n", result);
        write(client->sockfd, buffer, strlen(buffer));
    }

    close(client->sockfd);
    free(client);
    return NULL;
}

int main() {
    int server_fd, new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    pthread_t tid;

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket to the port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d\n", PORT);

    // Main server loop
    while (1) {
        client_t *new_client = malloc(sizeof(client_t));
        if (!new_client) {
            perror("Failed to allocate memory for client");
            continue; 
        }

        new_client->sockfd = accept(server_fd, (struct sockaddr *)&new_client->client_addr, &addr_len);
        if (new_client->sockfd < 0) {
            perror("Accept failed");
            free(new_client);
            continue;
        }

        // Create a new thread to handle the client
        if (pthread_create(&tid, NULL, handle_client, (void *)new_client) != 0) {
            perror("Thread creation failed");
            close(new_client->sockfd);
            free(new_client);
        }
        pthread_detach(tid); // Detach the thread to prevent memory leaks
    }

    // Cleaning up
    close(server_fd);
    return 0;
}