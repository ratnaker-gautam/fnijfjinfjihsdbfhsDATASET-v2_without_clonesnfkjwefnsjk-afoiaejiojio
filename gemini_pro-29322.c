//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFSIZE 1024

// Custom error messages
const char *error_messages[] = {
    "400 Bad Request",
    "403 Forbidden",
    "404 Not Found",
    "500 Internal Server Error"
};

// Custom MIME types
const char *mime_types[] = {
    "text/html",
    "text/plain",
    "application/json",
    "image/jpeg",
    "image/png"
};

// Handle client requests
void handle_request(int socket) {
    // Read the request from the client
    char buf[BUFSIZE];
    int nbytes = read(socket, buf, BUFSIZE);
    if (nbytes < 0) {
        perror("read");
        return;
    }

    // Parse the request line
    char *method = strtok(buf, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if the request is well-formed
    if (method == NULL || path == NULL || version == NULL) {
        send_error(socket, 400);
        return;
    }

    // Check if the method is supported
    if (strcmp(method, "GET") != 0) {
        send_error(socket, 405);
        return;
    }

    // Check if the path is valid
    if (strcmp(path, "/") == 0) {
        path = "/index.html";
    }

    // Open the file
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        send_error(socket, 404);
        return;
    }

    // Get the size of the file
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Determine the MIME type
    char *extension = strrchr(path, '.');
    int mime_type_index = -1;
    if (extension != NULL) {
        for (int i = 0; i < sizeof(mime_types) / sizeof(mime_types[0]); i++) {
            if (strcmp(extension, mime_types[i]) == 0) {
                mime_type_index = i;
            }
        }
    }

    // Send the response headers
    char response_headers[BUFSIZE];
    sprintf(response_headers, "HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %ld\r\n\r\n", mime_type_index >= 0 ? mime_types[mime_type_index] : "text/plain", file_size);
    send(socket, response_headers, strlen(response_headers), 0);

    // Send the file
    while (1) {
        char buf[BUFSIZE];
        int nbytes = fread(buf, 1, BUFSIZE, file);
        if (nbytes <= 0) {
            break;
        }
        send(socket, buf, nbytes, 0);
    }

    // Close the file
    fclose(file);
}

// Send an error response
void send_error(int socket, int error_code) {
    // Get the error message
    const char *error_message = error_messages[error_code - 400];

    // Send the response headers
    char response_headers[BUFSIZE];
    sprintf(response_headers, "HTTP/1.1 %d %s\r\nContent-Type: text/plain\r\nContent-Length: %ld\r\n\r\n", error_code, error_message, strlen(error_message));
    send(socket, response_headers, strlen(response_headers), 0);

    // Send the error message
    send(socket, error_message, strlen(error_message), 0);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the number of arguments is correct
    if (argc != 2) {
        printf("Usage: %s <port>\n", argv[0]);
        return 1;
    }

    // Get the port number
    int port = atoi(argv[1]);

    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket");
        return 1;
    }

    // Set the socket options
    int optval = 1;
    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("setsockopt");
        return 1;
    }

    // Bind the socket to the port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(socket_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for connections
    if (listen(socket_fd, 5) < 0) {
        perror("listen");
        return 1;
    }

    // Accept connections
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_socket = accept(socket_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Handle the client request
        handle_request(client_socket);

        // Close the client socket
        close(client_socket);
    }

    // Close the server socket
    close(socket_fd);

    return 0;
}