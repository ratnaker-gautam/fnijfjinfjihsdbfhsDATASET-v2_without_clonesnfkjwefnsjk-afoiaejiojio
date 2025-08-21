//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read the client's request
    bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Failed to read from socket");
        close(client_socket);
        return;
    }

    // Null-terminate and print the request for debugging
    buffer[bytes_read] = '\0';
    printf("Received request:\n%s\n", buffer);

    // Prepare a simple HTTP response
    const char *response_template = "HTTP/1.1 200 OK\r\n"
                                    "Content-Type: text/html\r\n"
                                    "Content-Length: %d\r\n"
                                    "Connection: close\r\n"
                                    "\r\n"
                                    "<html><body><h1>Hello, World!</h1></body></html>";

    // Calculate the length of the body
    int response_body_length = strlen("<html><body><h1>Hello, World!</h1></body></html>");
    char response[BUFFER_SIZE];

    // Create the full HTTP response
    int response_length = snprintf(response, sizeof(response), response_template, response_body_length);
    if (response_length < 0 || response_length >= sizeof(response)) {
        fprintf(stderr, "Response buffer too small\n");
        close(client_socket);
        return;
    }

    // Send the response back to the client
    write(client_socket, response, response_length);
    close(client_socket); // Close the connection to the client
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create a TCP socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Could not create socket");
        return EXIT_FAILURE;
    }

    // Set up the server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Bind to all available interfaces
    server_addr.sin_port = htons(PORT); // Convert port number to network byte order

    // Bind the socket to the specified port and IP address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept a new connection from a client
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Accepted a connection from %s:%d\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle the client's request in a separate function
        handle_client(client_socket);
    }

    // Close the server socket (this line will never be reached due to the while loop)
    close(server_socket);
    return EXIT_SUCCESS;
}