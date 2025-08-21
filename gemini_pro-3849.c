//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

// Define the maximum length of the request and response buffers
#define MAX_REQUEST_SIZE 4096
#define MAX_RESPONSE_SIZE 8192

// Define the port number for the proxy server
#define PROXY_PORT 8080

// Function to handle the client connection
void handle_client(int client_socket) {
    // Read the request from the client
    char request[MAX_REQUEST_SIZE];
    int request_length = read(client_socket, request, MAX_REQUEST_SIZE - 1);
    if (request_length == -1) {
        perror("Error reading request");
        close(client_socket);
        return;
    }

    // Check if the request is a valid HTTP request
    if (strncmp(request, "GET ", 4) != 0) {
        printf("Invalid request: %s", request);
        close(client_socket);
        return;
    }

    // Get the URL from the request
    char *url = request + 4;
    char *end_of_url = strchr(url, ' ');
    if (end_of_url == NULL) {
        printf("Invalid request: %s", request);
        close(client_socket);
        return;
    }
    *end_of_url = '\0';

    // Get the hostname and port from the URL
    char *hostname = url;
    char *port = strstr(url, ":");
    if (port == NULL) {
        port = "80";
    } else {
        *port = '\0';
        port++;
    }

    // Create a socket for the connection to the server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating server socket");
        close(client_socket);
        return;
    }

    // Connect to the server
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(atoi(port));
    server_address.sin_addr.s_addr = inet_addr(hostname);
    if (connect(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Error connecting to server");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Send the request to the server
    if (write(server_socket, request, request_length) == -1) {
        perror("Error sending request");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Read the response from the server
    char response[MAX_RESPONSE_SIZE];
    int response_length = read(server_socket, response, MAX_RESPONSE_SIZE - 1);
    if (response_length == -1) {
        perror("Error reading response");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Send the response to the client
    if (write(client_socket, response, response_length) == -1) {
        perror("Error sending response");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Close the connections
    close(server_socket);
    close(client_socket);
}

// Main function
int main() {
    // Create the proxy server socket
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket == -1) {
        perror("Error creating proxy socket");
        return EXIT_FAILURE;
    }

    // Set the proxy server socket to be reusable
    int reuse_addr = 1;
    if (setsockopt(proxy_socket, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(reuse_addr)) == -1) {
        perror("Error setting socket option");
        return EXIT_FAILURE;
    }

    // Bind the proxy server socket to the port
    struct sockaddr_in proxy_address;
    proxy_address.sin_family = AF_INET;
    proxy_address.sin_port = htons(PROXY_PORT);
    proxy_address.sin_addr.s_addr = INADDR_ANY;
    if (bind(proxy_socket, (struct sockaddr *)&proxy_address, sizeof(proxy_address)) == -1) {
        perror("Error binding socket");
        return EXIT_FAILURE;
    }

    // Listen for client connections
    if (listen(proxy_socket, 5) == -1) {
        perror("Error listening for client connections");
        return EXIT_FAILURE;
    }

    printf("Proxy server listening on port %d\n", PROXY_PORT);

    // Accept client connections and handle them
    while (1) {
        int client_socket = accept(proxy_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Error accepting client connection");
            continue;
        }

        handle_client(client_socket);
    }

    // Close the proxy server socket
    close(proxy_socket);

    return EXIT_SUCCESS;
}