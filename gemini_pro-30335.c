//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Let's keep things simple
#define MAX_REQUEST_SIZE 1024

// Our trusty web server function
void handle_request(int client_socket) {
    // Receive the request
    char request[MAX_REQUEST_SIZE];
    int request_length = recv(client_socket, request, MAX_REQUEST_SIZE, 0);

    // Parse the request
    char *method = strtok(request, " ");
    char *uri = strtok(NULL, " ");
    char *http_version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (method == NULL || uri == NULL || http_version == NULL) {
        send(client_socket, "HTTP/1.1 400 Bad Request\r\n\r\n", 27, 0);
        return;
    }

    // Handle the request
    if (strcmp(method, "GET") == 0) {
        // Serve the requested file
        char *path = uri;
        if (strcmp(path, "/") == 0) {
            path = "/index.html";
        }

        FILE *file = fopen(path, "r");
        if (file != NULL) {
            // Send the file contents
            char buffer[1024];
            while (fread(buffer, 1, sizeof(buffer), file) > 0) {
                send(client_socket, buffer, sizeof(buffer), 0);
            }
            fclose(file);
        } else {
            // File not found
            send(client_socket, "HTTP/1.1 404 Not Found\r\n\r\n", 25, 0);
        }
    } else {
        // Unsupported method
        send(client_socket, "HTTP/1.1 405 Method Not Allowed\r\n\r\n", 33, 0);
    }

    // Close the connection
    close(client_socket);
}

// Our main function
int main(int argc, char **argv) {
    // Create a listening socket
    int listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listening_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address and port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(listening_socket, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Start listening for connections
    if (listen(listening_socket, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Loop forever, accepting and handling connections
    while (1) {
        // Accept a connection
        int client_socket = accept(listening_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Handle the request in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, (void *(*)(void *))handle_request, (void *)client_socket);
        pthread_detach(thread);
    }

    // Close the listening socket
    close(listening_socket);

    return EXIT_SUCCESS;
}