//GEMINI-pro DATASET v1.0 Category: Browser Plugin ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Constants
#define PORT 8080
#define BUFFER_SIZE 1024

// Function prototypes
int create_server_socket(int port);
int accept_client_connection(int server_socket);
void handle_client_request(int client_socket);
void send_response(int client_socket, char *response);

int main() {
    // Create a server socket
    int server_socket = create_server_socket(PORT);

    // Listen for incoming client connections
    while (1) {
        // Accept a client connection
        int client_socket = accept_client_connection(server_socket);

        // Handle the client request in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, (void *)handle_client_request, (void *)client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}

int create_server_socket(int port) {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Could not create socket");
        exit(1);
    }

    // Set socket options
    int optval = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("Could not set socket options");
        exit(1);
    }

    // Bind the socket to the specified port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(port);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Could not bind socket to port");
        exit(1);
    }

    // Listen for incoming client connections
    if (listen(server_socket, 5) < 0) {
        perror("Could not listen for client connections");
        exit(1);
    }

    return server_socket;
}

int accept_client_connection(int server_socket) {
    // Accept a client connection
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket < 0) {
        perror("Could not accept client connection");
        exit(1);
    }

    return client_socket;
}

void handle_client_request(int client_socket) {
    // Receive the client request
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
        perror("Could not receive client request");
        exit(1);
    }

    // Parse the client request
    char *request_type = strtok(buffer, " ");
    char *request_path = strtok(NULL, " ");
    char *http_version = strtok(NULL, "\r\n");

    // Generate the response
    char response[BUFFER_SIZE];
    memset(response, 0, BUFFER_SIZE);
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>");

    // Send the response to the client
    send_response(client_socket, response);

    // Close the client socket
    close(client_socket);
}

void send_response(int client_socket, char *response) {
    // Send the response to the client
    int bytes_sent = send(client_socket, response, strlen(response), 0);
    if (bytes_sent < 0) {
        perror("Could not send response to client");
        exit(1);
    }
}