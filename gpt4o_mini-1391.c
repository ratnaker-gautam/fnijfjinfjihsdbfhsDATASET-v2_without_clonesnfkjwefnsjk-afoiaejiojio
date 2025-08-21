//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_TEMPLATE "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>"

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    
    // To ensure the content stays fresh.
    memset(buffer, 0, sizeof(buffer));
    
    // Receiving the HTTP request.
    read(client_socket, buffer, sizeof(buffer) - 1);

    // Logging the request for introspection.
    printf("Received request:\n%s\n", buffer);

    // Sending the HTTP response.
    write(client_socket, RESPONSE_TEMPLATE, strlen(RESPONSE_TEMPLATE));
    printf("Response sent to client.\n");

    // Closing client socket to free resources.
    close(client_socket);
    printf("Client socket closed.\n");
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating the socket.
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Setting options to the socket.
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Setting socket options failed");
        exit(EXIT_FAILURE);
    }
    
    // Defining the address structure.
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Accepting connections from any IP.
    address.sin_port = htons(PORT); // Setting the port number.

    // Binding the socket to the address.
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }
    
    // Running the server in a loop, ready to accept connections.
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accepting a client connection.
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accepting connection failed");
            exit(EXIT_FAILURE);
        }

        printf("New connection established.\n");

        // Handling the client in a separate function for better readability.
        handle_client(client_socket);
    }

    // Closing the server socket (this part will never be reached in this infinite loop).
    close(server_fd);
    return 0;
}