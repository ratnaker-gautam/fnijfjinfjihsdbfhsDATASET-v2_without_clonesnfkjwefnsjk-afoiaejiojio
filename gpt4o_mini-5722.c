//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function Prototypes
void start_server(int port);
void handle_request(int client_socket);
void send_response(int client_socket, const char *header, const char *body);
void not_found_response(int client_socket);
void serve_file(int client_socket, const char *filename);
char* get_mime_type(const char *filename);

int main() {
    start_server(PORT);
    return 0;
}

void start_server(int port) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server started on port %d\n", port);

    while (1) {
        // Accept an incoming connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        handle_request(client_socket);
        close(client_socket);
    }

    close(server_socket);
}

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, BUFFER_SIZE - 1);

    // Simple request parser to extract the requested file
    char method[8];
    char path[256];

    sscanf(buffer, "%s %s", method, path);
    
    if (strcmp(method, "GET") == 0) {
        // Remove the leading slash from path
        if (path[0] == '/') {
            memmove(path, path + 1, strlen(path));
        }

        serve_file(client_socket, path);
    } else {
        not_found_response(client_socket);
    }
}

void serve_file(int client_socket, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        not_found_response(client_socket);
        return;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    char *file_content = malloc(file_size + 1);
    fread(file_content, 1, file_size, file);
    file_content[file_size] = '\0';
    fclose(file);

    const char *mime_type = get_mime_type(filename);
    char header[128];
    sprintf(header, "HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %ld\r\n\r\n", mime_type, file_size);
    
    send_response(client_socket, header, file_content);
    free(file_content);
}

void send_response(int client_socket, const char *header, const char *body) {
    write(client_socket, header, strlen(header));
    write(client_socket, body, strlen(body));
}

void not_found_response(int client_socket) {
    const char *response = "HTTP/1.1 404 NOT FOUND\r\nContent-Type: text/plain\r\nContent-Length: 14\r\n\r\n404 Not Found";
    write(client_socket, response, strlen(response));
}

char* get_mime_type(const char *filename) {
    const char *extension = strrchr(filename, '.');
    if (!extension) return "text/plain";

    if (strcmp(extension, ".html") == 0) return "text/html";
    if (strcmp(extension, ".css") == 0) return "text/css";
    if (strcmp(extension, ".js") == 0) return "application/javascript";
    if (strcmp(extension, ".jpg") == 0) return "image/jpeg";
    if (strcmp(extension, ".png") == 0) return "image/png";
    if (strcmp(extension, ".gif") == 0) return "image/gif";

    return "application/octet-stream"; // Default fallback
}