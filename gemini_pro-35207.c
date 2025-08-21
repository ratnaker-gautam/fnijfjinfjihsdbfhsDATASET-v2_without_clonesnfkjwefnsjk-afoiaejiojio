//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: post-apocalyptic
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number for the proxy server
#define PROXY_PORT 8080

// Define the maximum buffer size for reading and writing data
#define BUFFER_SIZE 1024

// Function to handle client connections
void handle_client(int client_socket) {

    // Declare variables to store the client's request and the server's response
    char client_request[BUFFER_SIZE];
    char server_response[BUFFER_SIZE];

    // Read the client's request
    int bytes_read = read(client_socket, client_request, BUFFER_SIZE);
    if (bytes_read == -1) {
        perror("Error reading from client socket");
        close(client_socket);
        return;
    }

    // Parse the client's request to get the target server's address and port number
    char *request_line = strtok(client_request, "\r\n");
    char *method = strtok(request_line, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, " ");

    char *host_header = strstr(client_request, "Host: ");
    if (host_header == NULL) {
        printf("Error: No Host header in client request\n");
        close(client_socket);
        return;
    }

    char *host_name = strtok(host_header + 6, ":");
    char *host_port = strtok(NULL, ":");

    // Create a socket connection to the target server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating server socket");
        close(client_socket);
        return;
    }

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(atoi(host_port));
    if (inet_pton(AF_INET, host_name, &server_address.sin_addr) <= 0) {
        perror("Error converting host name to IP address");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Connect to the target server
    if (connect(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Error connecting to server");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Send the client's request to the target server
    if (write(server_socket, client_request, bytes_read) == -1) {
        perror("Error writing to server socket");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Read the server's response
    int bytes_received = read(server_socket, server_response, BUFFER_SIZE);
    if (bytes_received == -1) {
        perror("Error reading from server socket");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Send the server's response to the client
    if (write(client_socket, server_response, bytes_received) == -1) {
        perror("Error writing to client socket");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Close the client socket and the server socket
    close(client_socket);
    close(server_socket);
}

// Main program
int main() {

    // Create a socket for the proxy server
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket == -1) {
        perror("Error creating proxy socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket to be reusable
    int reuse_addr = 1;
    if (setsockopt(proxy_socket, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(reuse_addr)) == -1) {
        perror("Error setting socket to be reusable");
        exit(EXIT_FAILURE);
    }

    // Bind the proxy socket to the specified port number
    struct sockaddr_in proxy_address;
    memset(&proxy_address, 0, sizeof(proxy_address));
    proxy_address.sin_family = AF_INET;
    proxy_address.sin_port = htons(PROXY_PORT);
    proxy_address.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(proxy_socket, (struct sockaddr *)&proxy_address, sizeof(proxy_address)) == -1) {
        perror("Error binding proxy socket to port");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections on the proxy socket
    if (listen(proxy_socket, 10) == -1) {
        perror("Error listening on proxy socket");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections on the proxy socket
    while (1) {
        int client_socket = accept(proxy_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Error accepting client connection");
            continue;
        }

        // Create a new thread to handle the client connection
        pthread_t thread;
        if (pthread_create(&thread, NULL, (void *)handle_client, (void *)client_socket) != 0) {
            perror("Error creating thread");
            close(client_socket);
            continue;
        }

        // Detach the thread so that it can run independently of the main program
        pthread_detach(thread);
    }

    // Close the proxy socket
    close(proxy_socket);

    return EXIT_SUCCESS;
}