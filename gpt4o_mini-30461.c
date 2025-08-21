//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

void handle_client(int client_socket);
void send_response(int client_socket, const char *status, const char *content_type, const char *body);
void send_file(int client_socket, const char *filename);
char *get_content_type(const char *filename);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        // Accept incoming connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            perror("Accept failed");
            continue; // Continue to next iteration
        }

        // Handle client in a new function
        handle_client(client_socket);

        // Close the socket for this client
        close(client_socket);
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUF_SIZE];
    int bytes_read;

    // Read the HTTP request
    if ((bytes_read = read(client_socket, buffer, BUF_SIZE - 1)) < 0) {
        perror("Read failed");
        return;
    }
    
    buffer[bytes_read] = '\0'; // Null terminate the buffer

    // Simple parsing of the incoming request (only GET method supported)
    char method[16], path[128];
    sscanf(buffer, "%s %s", method, path);
    
    // Handling only simple GET requests
    if (strcmp(method, "GET") == 0) {
        // Remove leading slash from path
        char *filename = path + 1;
        if (strlen(filename) == 0) {
            filename = "index.html"; // Default filename
        }

        // Send response based on requested file
        send_file(client_socket, filename);
    } else {
        send_response(client_socket, "HTTP/1.1 501 Not Implemented", "text/plain", "Method Not Allowed");
    }
}

void send_response(int client_socket, const char *status, const char *content_type, const char *body) {
    char response[BUF_SIZE];

    // Create HTTP response
    sprintf(response, "%s\r\nContent-Type: %s\r\nContent-Length: %ld\r\n\r\n%s",
            status, content_type, strlen(body), body);
    
    // Send response
    send(client_socket, response, strlen(response), 0);
}

void send_file(int client_socket, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        send_response(client_socket, "HTTP/1.1 404 Not Found", "text/plain", "File Not Found");
        return;
    }

    char buffer[BUF_SIZE];
    size_t bytes_read;
    const char *content_type = get_content_type(filename);

    // Send headers
    send_response(client_socket, "HTTP/1.1 200 OK", content_type, "");

    // Send file content
    while ((bytes_read = fread(buffer, 1, BUF_SIZE, file)) > 0) {
        send(client_socket, buffer, bytes_read, 0);
    }

    fclose(file);
}

char *get_content_type(const char *filename) {
    if (strstr(filename, ".html") != NULL) {
        return "text/html";
    } else if (strstr(filename, ".css") != NULL) {
        return "text/css";
    } else if (strstr(filename, ".js") != NULL) {
        return "application/javascript";
    } else if (strstr(filename, ".jpg") != NULL || strstr(filename, ".jpeg") != NULL) {
        return "image/jpeg";
    } else if (strstr(filename, ".png") != NULL) {
        return "image/png";
    } else {
        return "application/octet-stream"; // Default for unknown types
    }
}