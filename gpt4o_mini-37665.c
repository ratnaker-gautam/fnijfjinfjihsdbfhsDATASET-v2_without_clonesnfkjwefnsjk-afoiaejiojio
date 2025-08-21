//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

void *handle_client(void *client_socket);
char *get_http_response(const char *content);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) == -1) {
        perror("Listening failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket == -1) {
            perror("Client connection failed");
            continue; // Handle error and continue accepting new connections
        }

        // Create thread to handle client
        pthread_t client_thread;
        if (pthread_create(&client_thread, NULL, handle_client, (void *)(intptr_t)client_socket) != 0) {
            perror("Failed to create thread");
            close(client_socket);
        }
        pthread_detach(client_thread); // Detach thread to free resources on exit
    }

    // Close server socket (will never reach this point in the infinite loop)
    close(server_socket);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = (int)(intptr_t)client_socket;
    char buffer[BUFFER_SIZE];

    // Read request from client
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Received request:\n%s\n", buffer);

    // Prepare the HTTP response
    const char *content = "<html><body><h1>Hello, World!</h1><p>Welcome to my simple web server!</p></body></html>";
    char *response = get_http_response(content);

    // Send response to client
    send(sock, response, strlen(response), 0);
    free(response); // Free the allocated response memory

    // Close the client socket
    close(sock);
    return NULL;
}

char *get_http_response(const char *content) {
    const char *http_header = "HTTP/1.1 200 OK\r\n"
                              "Content-Type: text/html; charset=UTF-8\r\n"
                              "Connection: close\r\n"
                              "\r\n";
    
    size_t response_size = strlen(http_header) + strlen(content) + 1;
    char *response = malloc(response_size);
    if (response == NULL) {
        perror("Failed to allocate memory for response");
        exit(EXIT_FAILURE);
    }

    // Construct the complete HTTP response
    snprintf(response, response_size, "%s%s", http_header, content);
    return response;
}