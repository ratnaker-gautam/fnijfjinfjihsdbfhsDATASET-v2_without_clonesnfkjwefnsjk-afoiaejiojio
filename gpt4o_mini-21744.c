//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int received = read(client_socket, buffer, BUFFER_SIZE - 1);
    buffer[received] = '\0';

    printf("Received request:\n%s\n", buffer);

    // Create a simple HTML page response
    const char *http_response_template = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html>"
        "<head><title>Welcome</title></head>"
        "<body>"
        "<h1>Hello, World!</h1>"
        "<p>This is a simple web server built in C!</p>"
        "</body>"
        "</html>";

    // Send response
    write(client_socket, http_response_template, strlen(http_response_template));
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address struct
    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    listen(server_socket, 5);
    printf("Server listening on port %d...\n", PORT);

    // Server loop
    while (1) {
        // Accept a new connection
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("ERROR on accept");
            continue;
        }

        // Handle the client request
        handle_client(client_socket);
    }

    // Clean up and close the server socket
    close(server_socket);
    return 0;
}