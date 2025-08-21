//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_HEADER "HTTP/1.1 200 OK\nContent-Type: text/html\nContent-Length: "
#define HTML_DIR "html/"

void handle_client(int client_socket);
void send_response(int client_socket, const char *message);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return EXIT_FAILURE;
    }

    // Initialize server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to the address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        // Accept a new connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("Accept failed");
            continue; // Skip to the next iteration
        }

        // Handle the client in a separate function
        handle_client(client_socket);
    }

    close(server_socket);
    return EXIT_SUCCESS;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, BUFFER_SIZE - 1);
    
    // Interpret the received request
    if (strstr(buffer, "GET / HTTP/1.1")) {
        const char *html = "<html><body><h1>Hello, World!</h1></body></html>";
        send_response(client_socket, html);
    } else if (strstr(buffer, "GET /about HTTP/1.1")) {
        const char *html = "<html><body><h1>About This Server</h1><p>This is a simple C web server.</p></body></html>";
        send_response(client_socket, html);
    } else if (strstr(buffer, "GET /index.html HTTP/1.1")) {
        // Serve an HTML file from the directory
        char filepath[BUFFER_SIZE];
        snprintf(filepath, sizeof(filepath), HTML_DIR "index.html");
        FILE *file = fopen(filepath, "r");
        
        if (file) {
            fseek(file, 0, SEEK_END);
            long file_size = ftell(file);
            rewind(file);

            char *file_content = malloc(file_size + 1);
            fread(file_content, 1, file_size, file);
            fclose(file);
            file_content[file_size] = '\0';

            char response[BUFFER_SIZE];
            snprintf(response, sizeof(response), 
                "%s%ld\n\n%s", RESPONSE_HEADER, file_size, file_content);
            send(client_socket, response, strlen(response), 0);
            free(file_content);
        } else {
            const char *error_html = "<html><body><h1>404 Not Found</h1></body></html>";
            send_response(client_socket, error_html);
        }
    } else {
        const char *error_html = "<html><body><h1>404 Not Found</h1></body></html>";
        send_response(client_socket, error_html);
    }

    close(client_socket);
}

void send_response(int client_socket, const char *message) {
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), "%s%ld\n\n%s", 
        RESPONSE_HEADER, strlen(message), message);
    send(client_socket, response, strlen(response), 0);
}