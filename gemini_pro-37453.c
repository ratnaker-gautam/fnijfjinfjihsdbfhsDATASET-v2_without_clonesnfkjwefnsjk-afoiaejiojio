//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// HTTP response codes
#define HTTP_OK 200
#define HTTP_NOT_FOUND 404
#define HTTP_BAD_REQUEST 400

// Maximum size of the request and response buffers
#define BUFFER_SIZE 4096

// Define the port number for the proxy server
#define PROXY_PORT 8080

int main() {
    // Create a listening socket for the proxy server
    int listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listening_socket < 0) {
        perror("Error creating listening socket");
        return 1;
    }

    // Set up the address structure for the listening socket
    struct sockaddr_in listening_address;
    memset(&listening_address, 0, sizeof(listening_address));
    listening_address.sin_family = AF_INET;
    listening_address.sin_addr.s_addr = INADDR_ANY;
    listening_address.sin_port = htons(PROXY_PORT);

    // Bind the listening socket to the address
    if (bind(listening_socket, (struct sockaddr *) &listening_address, sizeof(listening_address)) < 0) {
        perror("Error binding listening socket");
        return 1;
    }

    // Listen for incoming connections on the listening socket
    if (listen(listening_socket, 5) < 0) {
        perror("Error listening on listening socket");
        return 1;
    }

    // Main loop: accept incoming connections and handle requests
    while (1) {
        // Accept an incoming connection
        int client_socket = accept(listening_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Read the HTTP request from the client
        char request[BUFFER_SIZE];
        int request_length = read(client_socket, request, BUFFER_SIZE);
        if (request_length < 0) {
            perror("Error reading HTTP request");
            close(client_socket);
            continue;
        }

        // Parse the HTTP request
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check if the request is valid
        if (strcmp(method, "GET") != 0) {
            // Send an error response
            char error_response[BUFFER_SIZE];
            snprintf(error_response, BUFFER_SIZE, "HTTP/1.1 %d Bad Request\r\n\r\n", HTTP_BAD_REQUEST);
            write(client_socket, error_response, strlen(error_response));
            close(client_socket);
            continue;
        }

        // Extract the hostname and port from the path
        char *hostname = strtok(path, "/");
        char *port = strtok(NULL, "/");

        // If no port is specified, use the default port 80
        if (port == NULL) {
            port = "80";
        }

        // Create a socket to connect to the remote server
        int remote_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (remote_socket < 0) {
            perror("Error creating remote socket");
            close(client_socket);
            continue;
        }

        // Set up the address structure for the remote server
        struct sockaddr_in remote_address;
        memset(&remote_address, 0, sizeof(remote_address));
        remote_address.sin_family = AF_INET;
        remote_address.sin_addr.s_addr = inet_addr(hostname);
        remote_address.sin_port = htons(atoi(port));

        // Connect to the remote server
        if (connect(remote_socket, (struct sockaddr *) &remote_address, sizeof(remote_address)) < 0) {
            perror("Error connecting to remote server");
            close(client_socket);
            close(remote_socket);
            continue;
        }

        // Send the HTTP request to the remote server
        write(remote_socket, request, request_length);

        // Read the HTTP response from the remote server
        char response[BUFFER_SIZE];
        int response_length = read(remote_socket, response, BUFFER_SIZE);
        if (response_length < 0) {
            perror("Error reading HTTP response");
            close(client_socket);
            close(remote_socket);
            continue;
        }

        // Send the HTTP response to the client
        write(client_socket, response, response_length);

        // Close the client and remote sockets
        close(client_socket);
        close(remote_socket);
    }

    // Close the listening socket
    close(listening_socket);

    return 0;
}