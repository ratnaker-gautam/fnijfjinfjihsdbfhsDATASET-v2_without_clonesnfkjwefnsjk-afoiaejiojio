//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

void handle_client(int client_socket);
void send_response(int client_socket, const char *status, const char *content_type, const char *body);
void handle_signal(int signal);

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Handling SIGINT for graceful exit
    signal(SIGINT, handle_signal);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server started on port %d...\n", PORT);

    // Main loop to accept clients
    while (1) {
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue; // Continue to next iteration on failure
        }
        handle_client(client_socket);
    }

    return 0; // Unreachable but for good practice
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, BUFFER_SIZE);

    printf("Received request:\n%s\n", buffer);

    // Simple response
    if (strstr(buffer, "GET / HTTP/1.1")) {
        send_response(client_socket, "HTTP/1.1 200 OK", "text/html", "<h1>Hello, World!</h1>");
    } else {
        send_response(client_socket, "HTTP/1.1 404 Not Found", "text/html", "<h1>404 Not Found</h1>");
    }

    close(client_socket);
}

void send_response(int client_socket, const char *status, const char *content_type, const char *body) {
    char response[BUFFER_SIZE];

    // Create HTTP response with a header and body
    int response_length = snprintf(response, sizeof(response),
        "%s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s",
        status, content_type, strlen(body), body);

    send(client_socket, response, response_length, 0);
}

void handle_signal(int signal) {
    // Graceful shutdown on Ctrl+C
    if (signal == SIGINT) {
        printf("\nServer shutting down...\n");
        exit(0);
    }
}