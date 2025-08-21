//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define ROOT_DIR "./www" // Directory to store HTML files

void handle_client(int client_sock);
void send_response(int client_sock, const char *status, const char *content_type, const char *body);
void serve_file(int client_sock, const char *filename);

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Creating socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // Preparing the address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Binding failed");
        close(server_sock);
        return EXIT_FAILURE;
    }

    // Listening for incoming connections
    if (listen(server_sock, 10) == -1) {
        perror("Listening failed");
        close(server_sock);
        return EXIT_FAILURE;
    }

    printf("Simple Web Server is running on port %d...\n", PORT);

    while (1) {
        // Accepting a new connection
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len);
        if (client_sock == -1) {
            perror("Accepting connection failed");
            continue;
        }

        // Handle the client connection
        handle_client(client_sock);
        close(client_sock);
    }

    close(server_sock);
    return 0;
}

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // Read the client's request
    bytes_read = read(client_sock, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
        perror("Failed to read from client");
        return;
    }
    
    buffer[bytes_read] = '\0';
    printf("Request received:\n%s", buffer);

    // Parse the HTTP request (only get method for simplicity)
    char method[10], path[256];
    sscanf(buffer, "%s %s", method, path);

    // Convert URI to file path
    if (strcmp(path, "/") == 0) {
        // Serve index.html if root
        serve_file(client_sock, "/index.html");
    } else {
        // Serve the requested file
        serve_file(client_sock, path);
    }
}

void serve_file(int client_sock, const char *filename) {
    char file_path[BUFFER_SIZE];
    snprintf(file_path, sizeof(file_path), "%s%s", ROOT_DIR, filename);
    
    FILE *file = fopen(file_path, "r");
    if (!file) {
        // File not found error
        send_response(client_sock, "HTTP/1.1 404 Not Found", "text/plain", "404 Not Found");
        return;
    }

    // Read the content of the file
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);
    char *file_content = malloc(file_size + 1);
    fread(file_content, 1, file_size, file);
    file_content[file_size] = '\0';
    fclose(file);

    // Send HTTP response with file content
    send_response(client_sock, "HTTP/1.1 200 OK", "text/html", file_content);
    free(file_content);
}

void send_response(int client_sock, const char *status, const char *content_type, const char *body) {
    // Create the HTTP response
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response),
             "%s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n"
             "\r\n"
             "%s",
             status, content_type, strlen(body), body);

    // Send the response to the client
    send(client_sock, response, strlen(response), 0);
}