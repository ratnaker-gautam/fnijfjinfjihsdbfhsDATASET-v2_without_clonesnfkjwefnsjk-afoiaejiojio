//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 8192
#define PORT 8080

void handle_client(int client_socket);
void forward_request(int client_socket, char *request);
void read_response(int server_socket, int client_socket);
void error(const char *msg);

int main(void) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Step 1: Create a TCP socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error opening socket");
    }

    // Step 2: Set up the address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT); // Set port number

    // Step 3: Bind the socket to the specified IP and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error binding socket");
    }

    // Step 4: Start listening for incoming connections
    listen(server_socket, 5);
    printf("Proxy server listening on port %d\n", PORT);

    while (1) {
        // Step 5: Accept an incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            error("Error accepting connection");
        }
        // Step 6: Handle the client in a separate function
        handle_client(client_socket);
        close(client_socket); // Close client socket after handling
    }

    close(server_socket); // Close server socket
    return 0;
}

// Function to handle communication with the client
void handle_client(int client_socket) {
    char request[BUFFER_SIZE];

    // Step 7: Read the HTTP request from the client
    int bytes_read = read(client_socket, request, sizeof(request) - 1);
    if (bytes_read <= 0) {
        error("Error reading from client");
    }
    request[bytes_read] = '\0'; // Null-terminate the request string

    // Step 8: Forward the request to the target server
    forward_request(client_socket, request);
}

// Function to forward the client's request to the target server
void forward_request(int client_socket, char *request) {
    char host[128] = {0};
    int port = 80; // Default HTTP port
    sscanf(request, "GET http://%127[^:/]:%d", host, &port);
    
    int server_socket;
    struct sockaddr_in server_addr;

    // Step 9: Create a socket for the server
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error opening server socket");
    }

    // Step 10: Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;

    // Step 11: Convert hostname to IP address
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        error("Invalid address / Address not supported");
    }

    server_addr.sin_port = htons(port);

    // Step 12: Connect to the target server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Step 13: Send the HTTP request to the server
    write(server_socket, request, strlen(request));

    // Step 14: Read the response from the server and send it back to the client
    read_response(server_socket, client_socket);

    close(server_socket); // Close server socket
}

// Function to read the response from the server and send it to the client
void read_response(int server_socket, int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // Step 15: Continuously read the response and send it to the client
    while ((bytes_read = read(server_socket, buffer, sizeof(buffer))) > 0) {
        write(client_socket, buffer, bytes_read);
    }
}

// Error handling function
void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}