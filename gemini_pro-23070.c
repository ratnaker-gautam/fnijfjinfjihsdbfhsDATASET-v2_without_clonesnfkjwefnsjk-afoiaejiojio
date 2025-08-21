//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Define the port number for the server
#define PORT 8080

// Define the maximum number of clients that can connect to the server
#define MAX_CLIENTS 10

// Define the maximum size of the request buffer
#define MAX_REQUEST_SIZE 1024

// Define the default response message
#define DEFAULT_RESPONSE "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Hello, world!</h1>"

// Function to handle client requests
void handle_client(int client_socket) {
    // Read the request from the client
    char request[MAX_REQUEST_SIZE];
    int bytes_received = recv(client_socket, request, MAX_REQUEST_SIZE, 0);

    // Check if the request was successfully received
    if (bytes_received < 0) {
        perror("recv");
        return;
    }

    // Print the request to the console
    printf("Received request:\n%s", request);

    // Send the response to the client
    int bytes_sent = send(client_socket, DEFAULT_RESPONSE, strlen(DEFAULT_RESPONSE), 0);

    // Check if the response was successfully sent
    if (bytes_sent < 0) {
        perror("send");
        return;
    }

    // Close the client socket
    close(client_socket);
}

// Main function
int main() {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Check if the socket was successfully created
    if (server_socket < 0) {
        perror("socket");
        return 1;
    }

    // Define the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    int bind_status = bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address));

    // Check if the socket was successfully bound to the server address
    if (bind_status < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    int listen_status = listen(server_socket, MAX_CLIENTS);

    // Check if the socket is listening for incoming connections
    if (listen_status < 0) {
        perror("listen");
        return 1;
    }

    // Accept incoming connections
    while (1) {
        // Accept a new connection
        int client_socket = accept(server_socket, NULL, NULL);

        // Check if the connection was successfully accepted
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Handle the client request
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}