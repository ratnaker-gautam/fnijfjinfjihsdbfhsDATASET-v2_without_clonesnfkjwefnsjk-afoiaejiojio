//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 256

void* handle_client(void* arg);

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&address, &addrlen)) < 0) {
            perror("accept failed");
            continue;
        }

        // Create a new thread for the client connection
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void*)(intptr_t)client_fd) != 0) {
            perror("pthread_create failed");
            close(client_fd);
        }

        // Detach the thread to allow for automatic reaping
        pthread_detach(thread_id);
    }

    close(server_fd);
    return 0;
}

void* handle_client(void* arg) {
    int client_fd = (intptr_t)arg;
    char buffer[BUFFER_SIZE] = {0};

    // Read message from client
    int read_size = read(client_fd, buffer, BUFFER_SIZE);
    if (read_size > 0) {
        buffer[read_size] = '\0'; // Null-terminate
        printf("Received from client: %s\n", buffer);

        // Convert to uppercase
        for (int i = 0; buffer[i]; i++) {
            buffer[i] = toupper(buffer[i]);
        }

        // Send back the response
        send(client_fd, buffer, strlen(buffer), 0);
    }

    close(client_fd);
    printf("Client disconnected.\n");
    return NULL;
}