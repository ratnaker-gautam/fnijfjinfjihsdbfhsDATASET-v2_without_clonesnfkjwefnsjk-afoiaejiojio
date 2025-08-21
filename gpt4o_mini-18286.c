//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: portable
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
void send_response(int client_socket, const char *status, const char *content_type, const char *body);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        // Accept incoming client connections
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Connection accept failed");
            continue;
        }

        printf("Client connected\n");

        // Create a new thread to handle the client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)&client_socket) != 0) {
            perror("Thread creation failed");
            close(client_socket);
        } else {
            pthread_detach(thread_id); // Detach the thread to avoid memory leaks
        }
    }

    // Close the server socket (this line will never be reached in this implementation)
    close(server_socket);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // Read the request
    bytes_read = read(sock, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Failed to read request");
        close(sock);
        return NULL;
    }

    // Null-terminate the buffer to treat it as a string
    buffer[bytes_read] = '\0';

    printf("Request:\n%s\n", buffer);

    // Parse HTTP request (this basic example does not handle all aspects)
    if (strstr(buffer, "GET / ") != NULL) {
        send_response(sock, "HTTP/1.1 200 OK", "text/html", "<h1>Welcome to Simple Web Server!</h1>");
    } else if (strstr(buffer, "GET /hello ") != NULL) {
        send_response(sock, "HTTP/1.1 200 OK", "text/html", "<h1>Hello, World!</h1>");
    } else {
        send_response(sock, "HTTP/1.1 404 Not Found", "text/html", "<h1>404 Not Found</h1>");
    }

    // Close the client socket
    close(sock);
    return NULL;
}

void send_response(int client_socket, const char *status, const char *content_type, const char *body) {
    // Prepare the HTTP response
    char response[BUFFER_SIZE];
    int content_length = strlen(body);
    
    snprintf(response, sizeof(response),
             "%s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %d\r\n"
             "Connection: close\r\n"
             "\r\n"
             "%s",
             status, content_type, content_length, body);
             
    // Send the response to the client
    write(client_socket, response, strlen(response));
    printf("Response sent\n");
}