//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10

void *handle_client(void *client_socket);
void respond_with_file(int client_socket, const char *file_path);
void send_response(int client_socket, const char *status, const char *body);
void log_request(const char *request);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    // Creating socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Preparing the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Binding the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Listening for incoming connections
    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d...\n", PORT);
    
    while (1) {
        // Accepting a new connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("Accept failed");
            continue; // To continue accepting new connections
        }

        // Handle client in a new thread
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)client_socket) != 0) {
            perror("Failed to create thread");
            close(client_socket);
        } else {
            pthread_detach(thread_id); // Detach the thread to let it run independently
        }
    }

    close(server_socket);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = (intptr_t)client_socket;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // Read the client's request
    bytes_read = read(sock, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Failed to read from socket");
        close(sock);
        return NULL;
    }
    
    buffer[bytes_read] = '\0'; // Null-terminate the received data

    // Log the request
    log_request(buffer);

    // Simple request parsing: Only GET requests are handled
    char method[8], path[256], version[16];
    if (sscanf(buffer, "%s %s %s", method, path, version) == 3) {
        // Handle only GET requests
        if (strcmp(method, "GET") == 0) {
            if (strcmp(path, "/") == 0) {
                respond_with_file(sock, "index.html");
            } else {
                respond_with_file(sock, path + 1); // Remove leading '/'
            }
        } else {
            send_response(sock, "HTTP/1.1 405 Method Not Allowed", "This method is not allowed");
        }
    } else {
        send_response(sock, "HTTP/1.1 400 Bad Request", "Invalid request");
    }

    close(sock);
    return NULL;
}

void respond_with_file(int client_socket, const char *file_path) {
    FILE *file = fopen(file_path, "r");
    if (file) {
        fseek(file, 0, SEEK_END);
        long file_size = ftell(file);
        fseek(file, 0, SEEK_SET);

        char *file_buffer = (char *)malloc(file_size + 1);
        fread(file_buffer, 1, file_size, file);
        file_buffer[file_size] = '\0';

        send_response(client_socket, "HTTP/1.1 200 OK", file_buffer);
        free(file_buffer);
        fclose(file);
    } else {
        send_response(client_socket, "HTTP/1.1 404 Not Found", "File not found");
    }
}

void send_response(int client_socket, const char *status, const char *body) {
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), "%s\r\nContent-Length: %ld\r\n\r\n%s", 
             status, strlen(body), body);
    write(client_socket, response, strlen(response));
}

void log_request(const char *request) {
    FILE *log_file = fopen("server.log", "a");
    if (log_file) {
        fprintf(log_file, "%s\n", request);
        fclose(log_file);
    }
}