//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Define the maximum size of the buffer for receiving data
#define MAX_BUFFER_SIZE 1024

// Define the port number for the proxy to listen on
#define PROXY_PORT 8080

// Define the port number for the server to connect to
#define SERVER_PORT 80

// The main function is the entry point for the program
int main() {
    // Create a socket for the proxy to listen on
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket == -1) {
        perror("Error creating proxy socket");
        exit(1);
    }

    // Set the socket options for the proxy
    int reuse_addr = 1;
    if (setsockopt(proxy_socket, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(int)) == -1) {
        perror("Error setting proxy socket options");
        exit(1);
    }

    // Bind the proxy socket to the specified port
    struct sockaddr_in proxy_addr;
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PROXY_PORT);
    proxy_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(proxy_socket, (struct sockaddr *) &proxy_addr, sizeof(proxy_addr)) == -1) {
        perror("Error binding proxy socket");
        exit(1);
    }

    // Listen for connections on the proxy socket
    if (listen(proxy_socket, 5) == -1) {
        perror("Error listening for connections on proxy socket");
        exit(1);
    }

    // Accept connections from clients
    while (1) {
        // Accept a connection from a client
        int client_socket = accept(proxy_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Error accepting connection from client");
            continue;
        }

        // Create a socket for the server
        int server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket == -1) {
            perror("Error creating server socket");
            close(client_socket);
            continue;
        }

        // Connect the server socket to the specified server
        struct sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(SERVER_PORT);
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        if (connect(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
            perror("Error connecting server socket");
            close(client_socket);
            close(server_socket);
            continue;
        }

        // Fork a child process to handle the client connection
        pid_t pid = fork();
        if (pid == -1) {
            perror("Error forking child process");
            close(client_socket);
            close(server_socket);
            continue;
        }

        // In the child process, handle the client connection
        if (pid == 0) {
            // Receive the request from the client
            char buffer[MAX_BUFFER_SIZE];
            int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
            if (bytes_received == -1) {
                perror("Error receiving request from client");
                close(client_socket);
                close(server_socket);
                exit(1);
            }

            // Send the request to the server
            if (send(server_socket, buffer, bytes_received, 0) == -1) {
                perror("Error sending request to server");
                close(client_socket);
                close(server_socket);
                exit(1);
            }

            // Receive the response from the server
            memset(buffer, 0, sizeof(buffer));
            int bytes_sent = recv(server_socket, buffer, sizeof(buffer), 0);
            if (bytes_sent == -1) {
                perror("Error receiving response from server");
                close(client_socket);
                close(server_socket);
                exit(1);
            }

            // Send the response to the client
            if (send(client_socket, buffer, bytes_sent, 0) == -1) {
                perror("Error sending response to client");
                close(client_socket);
                close(server_socket);
                exit(1);
            }

            // Close the client socket and the server socket
            close(client_socket);
            close(server_socket);

            // Exit the child process
            exit(0);
        }

        // In the parent process, continue listening for connections
        close(client_socket);
    }

    // Close the proxy socket
    close(proxy_socket);

    return 0;
}