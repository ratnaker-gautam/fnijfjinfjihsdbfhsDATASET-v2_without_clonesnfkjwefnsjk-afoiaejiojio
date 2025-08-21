//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function prototypes
void *handle_client(void *new_socket);
void error(const char *msg);

// Main function for server
int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("Socket failed");
    }

    // Attach socket to the PORT
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("setsockopt failed");
    }

    // Define the type of socket created
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Local address
    address.sin_port = htons(PORT); // Port number

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("Bind failed");
    }

    // Start listening for clients
    if (listen(server_fd, 3) < 0) {
        error("Listen failed");
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept loop
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            error("Accept failed");
        }
        printf("New connection accepted.\n");

        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)&new_socket) != 0) {
            error("Thread creation failed");
        }
        pthread_detach(thread_id); // Detach the thread to allow it to clean up on its own
    }

    return 0;
}

// Client handler function
void *handle_client(void *new_socket) {
    int sock = *(int *)new_socket;
    char buffer[BUFFER_SIZE] = {0};
    int valread;

    while ((valread = read(sock, buffer, BUFFER_SIZE)) > 0) {
        printf("Received: %s\n", buffer);
        send(sock, buffer, strlen(buffer), 0); // Echo back the message
        memset(buffer, 0, BUFFER_SIZE); // Clear the buffer
    }

    printf("Client disconnected.\n");
    close(sock);
    return NULL;
}

// Error handling function
void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Client Code
int main_client() {
    int sock = 0;
    struct sockaddr_in serv_addr;

    // Creating socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket creation error");
    }

    serv_addr.sin_family = AF_INET; // IPv4
    serv_addr.sin_port = htons(PORT); // Port number

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("Connection Failed");
    }

    char *message = "Hello, Server!";
    send(sock, message, strlen(message), 0);
    printf("Message sent to Server: %s\n", message);

    // Receive echo
    char buffer[BUFFER_SIZE] = {0};
    read(sock, buffer, BUFFER_SIZE);
    printf("Echo from Server: %s\n", buffer);

    close(sock);
    return 0;
}