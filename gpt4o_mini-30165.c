//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function declarations
void handle_client(int client_socket);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Creating socket file descriptor
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Allowing the socket to reuse the address
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Defining server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket to the defined address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Preparing for listening
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("🚀 A simple web server is up and running at http://localhost:%d\n", PORT);
    
    while (1) {
        // Accepting incoming connection
        printf("👂 Waiting for incoming connections...\n");
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }
        
        // Handling client request
        printf("🔗 New connection accepted!\n");
        handle_client(client_socket);
        
        // Closing the client socket
        close(client_socket);
        printf("👋 Client disconnected.\n");
    }

    // Closing the server socket (never reached in this infinite loop)
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    read(client_socket, buffer, BUFFER_SIZE);
    printf("📜 Request received:\n%s\n", buffer);

    // Preparing a simple HTML response
    const char *html_response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n\r\n"
        "<html>"
        "<head><title>Welcome to the Simple Web Server</title></head>"
        "<body>"
        "<h1>Hello, Visitor!</h1>"
        "<p>This is a simple web server built in C.</p>"
        "<p>Feel free to explore!</p>"
        "</body>"
        "</html>";

    // Sending the response to the client
    write(client_socket, html_response, strlen(html_response));
    printf("📤 Response sent to the client.\n");
}