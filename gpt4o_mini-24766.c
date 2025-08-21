//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define HTML_HEADER "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
#define HTML_PAGE "<html><body><h1>Welcome to My Artistic Web Server!</h1><p>Colors, shapes, and the rhythm of the web!</p></body></html>"

void decorate_server() {
    printf("*********************************\n");
    printf("*     Artistic Web Server       *\n");
    printf("*         Version 1.0          *\n");
    printf("*********************************\n");
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Failed to read from socket");
        close(client_socket);
        return;
    }

    buffer[bytes_read] = '\0';  // Null-terminate the buffer
    printf("Received request:\n%s\n", buffer);

    // Construct the response
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), "%s%s", HTML_HEADER, HTML_PAGE);

    // Send the response
    write(client_socket, response, strlen(response));

    // Close the client socket after sending the response
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    decorate_server();  // Show artistic decoration in terminal

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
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

    printf("🎨 Server is running on http://127.0.0.1:%d\n", PORT);
    printf("✨ Waiting for connections...\n");

    // Main loop to accept clients
    while (1) {
        // Accept a client socket
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Failed to accept client");
            continue;  // Continue accepting other clients
        }

        // Handle the client request in a separate function
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}