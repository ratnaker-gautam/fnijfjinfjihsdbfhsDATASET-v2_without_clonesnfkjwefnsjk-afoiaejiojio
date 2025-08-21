//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// A retro-style function to handle HTTP requests
void handle_request(int client_fd) {
    char buffer[1024];
    int bytes_read;

    // Read the HTTP request from the client
    bytes_read = read(client_fd, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
        perror("Error reading HTTP request");
        return;
    }

    // Parse the HTTP request
    char *request_line = strtok(buffer, "\r\n");
    char *method = strtok(request_line, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, "\r\n");

    // Check if the HTTP request is valid
    if (strcmp(method, "GET") != 0 || strcmp(protocol, "HTTP/1.1") != 0) {
        // Send a 400 Bad Request response
        char *error_response = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
        write(client_fd, error_response, strlen(error_response));
        return;
    }

    // Check if the requested path is valid
    if (strcmp(path, "/") != 0 && strcmp(path, "/index.html") != 0) {
        // Send a 404 Not Found response
        char *error_response = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
        write(client_fd, error_response, strlen(error_response));
        return;
    }

    // Send a 200 OK response
    char *ok_response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 12\r\n\r\nHello, world!";
    write(client_fd, ok_response, strlen(ok_response));
}

int main() {
    // Create a socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error creating socket");
        return -1;
    }

    // Bind the socket to an address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        return -1;
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        perror("Error listening for connections");
        return -1;
    }

    // Accept incoming connections and handle them
    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) {
            perror("Error accepting connection");
            continue;
        }

        handle_request(client_fd);

        close(client_fd);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}