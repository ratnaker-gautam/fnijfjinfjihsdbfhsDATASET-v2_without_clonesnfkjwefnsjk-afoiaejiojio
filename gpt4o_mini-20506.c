//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void respond(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_read <= 0) {
        perror("Failed to read from socket");
        return;
    }
    
    buffer[bytes_read] = '\0'; // Null-terminate the buffer

    // Provide a playful HTTP response
    const char *response_template =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html; charset=UTF-8\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html>"
        "<head><title>Welcome to the Curious C Server</title></head>"
        "<body><h1>Hello, Curious Traveler!</h1>"
        "<p>You've stumbled upon a charming little web server crafted in C!</p>"
        "<p>Here’s an amusing thought: Did you know that C originally stood for 'Curious'?</p>"
        "<p>Until next time, keep exploring!</p>"
        "</body>"
        "</html>";

    write(client_socket, response_template, strlen(response_template));
    close(client_socket);
}

void setup_server() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_length = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the specified port
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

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

    printf("Curious C Server is running on port %d...\n", PORT);

    // Accept connections in a loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_length);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        printf("New connection accepted!\n");

        respond(client_socket);
    }

    // Close the server socket (unreachable code in this example)
    close(server_socket);
}

int main() {
    setup_server();
    return 0;
}