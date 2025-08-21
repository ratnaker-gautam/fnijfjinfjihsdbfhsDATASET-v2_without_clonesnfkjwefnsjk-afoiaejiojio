//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 2048

void respond(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;
    
    // Clear the buffer
    memset(buffer, 0, BUFFER_SIZE);

    // Read client message
    read_size = read(client_socket, buffer, sizeof(buffer) - 1);
    if (read_size < 0) {
        perror("recv failed");
        close(client_socket);
        return;
    }

    // Prepare the HTTP response
    const char *html_response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<!DOCTYPE html>"
        "<html>"
        "<head>"
        "<meta charset='UTF-8'>"
        "<title>Color Changer</title>"
        "<script>"
        "function changeColor(color) {"
        "  document.body.style.backgroundColor = color;"
        "}"
        "</script>"
        "</head>"
        "<body>"
        "<h1>Change Background Color</h1>"
        "<button onclick=\"changeColor('red')\">Red</button>"
        "<button onclick=\"changeColor('blue')\">Blue</button>"
        "<button onclick=\"changeColor('green')\">Green</button>"
        "<button onclick=\"changeColor('white')\">White</button>"
        "</body>"
        "</html>";

    // Send response to the client
    write(client_socket, html_response, strlen(html_response));
    
    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    // Create the socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Any incoming interface
    server_addr.sin_port = htons(PORT); // Specific port

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connections
        addr_size = sizeof(client_addr);
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_size)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Respond to the client
        respond(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}