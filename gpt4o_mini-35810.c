//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    
    if (bytes_read > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer for safe processing
        printf("Received request:\n%s\n", buffer);

        // Prepare an HTTP response
        char *response = "HTTP/1.1 200 OK\r\n"
                         "Content-Type: text/html\r\n"
                         "Connection: close\r\n"
                         "\r\n"
                         "<html>"
                         "<head><title>Welcome to My Simple Server!</title></head>"
                         "<body>"
                         "<h1>Hello, World!</h1>"
                         "<p>This is a simple web server written in C!</p>"
                         "<p>Enjoy exploring!</p>"
                         "</body>"
                         "</html>";

        // Send the response
        write(client_socket, response, strlen(response));
        printf("Response sent to client.\n");
    } else {
        fprintf(stderr, "Error reading from socket\n");
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }
    printf("Socket created successfully!\n");

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP address
    server_addr.sin_port = htons(PORT); // Specify the port number

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return EXIT_FAILURE;
    }
    printf("Bind successful on port %d!\n", PORT);

    // Listen for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        return EXIT_FAILURE;
    }
    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept a connection from a client
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        printf("Accepted a connection from a client!\n");

        // Handle the client in a separate function
        handle_client(client_socket);
    }

    // Cleanup and close the server socket
    close(server_socket);
    printf("Server shutdown. Goodbye!\n");
    return EXIT_SUCCESS;
}