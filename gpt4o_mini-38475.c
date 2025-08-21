//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

void serve_client(int client_socket);
void send_html_response(int client_socket, const char *body);
void handle_request(const char *request, char *response_body);

typedef struct {
    char *title;
    char *body;
} CyberpunkTheme;

CyberpunkTheme theme = {
    .title = "Neon Dreams: Urban Echoes",
    .body = "<h1>Welcome to the Dystopia</h1>"
            "<p>In the shadows of megacities, data flows like neon rivers. "
            "Feel the pulse of the electric heartbeat in this virtual realm.</p>"
};

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Cyberpunk Web Server is running on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_size);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue;
        }
        
        printf("New connection accepted!\n");
        serve_client(client_socket);
        close(client_socket);
    }

    close(server_socket);
    return 0;
}

void serve_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Clear buffer and read client request
    memset(buffer, 0, BUFFER_SIZE);
    read_size = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (read_size < 0) {
        perror("Failed to read from socket");
        return;
    }

    printf("Received request:\n%s\n", buffer);
    
    char response_body[BUFFER_SIZE];
    handle_request(buffer, response_body);
    send_html_response(client_socket, response_body);
}

void send_html_response(int client_socket, const char *body) {
    char response[BUFFER_SIZE];
    int response_length;

    response_length = snprintf(response, BUFFER_SIZE, 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s", strlen(body), body);

    write(client_socket, response, response_length);
}

void handle_request(const char *request, char *response_body) {
    // Check for a simple GET request
    if (strstr(request, "GET") && strstr(request, "/")) {
        snprintf(response_body, BUFFER_SIZE, 
            "<html><head><title>%s</title></head><body>%s</body></html>", 
            theme.title, theme.body);
    } else {
        snprintf(response_body, BUFFER_SIZE, 
            "<html><head><title>Error</title></head><body><h1>404 Not Found</h1></body></html>");
    }
}