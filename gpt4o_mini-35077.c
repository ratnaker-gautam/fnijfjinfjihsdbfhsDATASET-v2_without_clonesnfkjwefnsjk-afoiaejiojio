//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 10

void *handle_client(void *client_socket);
void send_response(int client_socket, const char *response);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    pthread_t thread_id;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Bind to all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_socket, BACKLOG) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    // Accept clients infinitely
    while (1) {
        // Accept a new connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue; // Continue to accept next connection
        }

        printf("Accepted a client connection...\n");

        // Create a new thread to handle the client
        if (pthread_create(&thread_id, NULL, handle_client, (void *)&client_socket) != 0) {
            perror("Thread creation failed");
            close(client_socket);
        }

        // Detach the thread so resources are freed when it terminates
        pthread_detach(thread_id);
    }

    // Close server socket (will never reach here in this example)
    close(server_socket);
    return 0;
}

// Function to handle the client request
void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUFFER_SIZE] = {0};
    int read_size;

    // Read message from client
    if ((read_size = read(sock, buffer, sizeof(buffer))) < 0) {
        perror("Read failed");
        close(sock);
        return NULL;
    }

    // Null terminate the received data
    buffer[read_size] = '\0';
    printf("Received: %s\n", buffer);

    // Prepare a simple response
    const char *response = "Hello from the server!";
    
    // Send back a response
    send_response(sock, response);
    
    // Close the client socket
    close(sock);
    printf("Closed client connection.\n");
    return NULL;
}

// Function to send a response to the client
void send_response(int client_socket, const char *response) {
    int response_length = strlen(response);
    if (send(client_socket, response, response_length, 0) < 0) {
        perror("Send failed");
    } else {
        printf("Sent response: %s\n", response);
    }
}