//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number for the server
#define PORT 8080

// Define the maximum number of connections the server can handle
#define MAX_CONNECTIONS 5

// Define the maximum size of the request buffer
#define MAX_REQUEST_SIZE 1024

// Create a socket and set it up for listening
int create_server_socket() {
    int server_socket;
    struct sockaddr_in server_address;

    // Create a new socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket to address");
        exit(EXIT_FAILURE);
    }

    // Listen for connections on the socket
    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }

    return server_socket;
}

// Handle a client connection
void handle_client_connection(int client_socket) {
    char request[MAX_REQUEST_SIZE];
    char response[MAX_REQUEST_SIZE];

    // Read the request from the client
    int request_size = read(client_socket, request, MAX_REQUEST_SIZE);
    if (request_size < 0) {
        perror("Error reading request from client");
        close(client_socket);
        return;
    }

    // Parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Generate the response
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>");

    // Write the response to the client
    int response_size = write(client_socket, response, strlen(response));
    if (response_size < 0) {
        perror("Error writing response to client");
        close(client_socket);
        return;
    }

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket;
    int client_socket;
    struct sockaddr_in client_address;
    socklen_t client_address_size;

    // Create a server socket
    server_socket = create_server_socket();

    while (1) {
        // Accept a client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_size);
        if (client_socket < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Handle the client connection
        handle_client_connection(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}