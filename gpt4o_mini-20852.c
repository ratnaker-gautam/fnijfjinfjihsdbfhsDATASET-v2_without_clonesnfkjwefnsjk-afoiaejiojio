//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: curious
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

void *handle_client(void *arg) {
    int sock = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(sock, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0'; // Null terminate the string

        // Broadcast message to all clients
        for (int i = 0; i < client_count; i++) {
            if (client_sockets[i] != sock) { // Don't send to the sender
                write(client_sockets[i], buffer, bytes_read);
            }
        }
    }

    // Remove the socket from the client list
    close(sock);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == sock) {
            client_sockets[i] = client_sockets[--client_count]; // Remove and shift
            break;
        }
    }
    return NULL;
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    pthread_t tid;

    // Creating the socket
    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // Configure the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_sock);
        return EXIT_FAILURE;
    }

    // Start listening for incoming connections
    if (listen(server_sock, 3) < 0) {
        perror("Listen failed");
        close(server_sock);
        return EXIT_FAILURE;
    }

    printf("Chat server started on port %d. Waiting for clients...\n", PORT);

    // Main server loop
    while (1) {
        // Accept new client connection
        if ((client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Client accept failed");
            continue;
        }

        // If max clients reached, reject new connection
        if (client_count >= MAX_CLIENTS) {
            printf("Max clients reached. Connection rejected.\n");
            close(client_sock);
            continue;
        }

        // Add the new client socket to the array
        client_sockets[client_count++] = client_sock;
        printf("New client connected: %d\n", client_sock);

        // Create a thread to handle the new client
        if (pthread_create(&tid, NULL, handle_client, (void *)&client_sock) != 0) {
            perror("Thread creation failed");
            client_count--;
            close(client_sock);
        } else {
            pthread_detach(tid);  // Detach the thread to free resources on exit
        }
    }

    close(server_sock);
    return EXIT_SUCCESS;
}