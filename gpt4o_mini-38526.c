//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void log_request(const char *request) {
    FILE *log_file = fopen("request_log.txt", "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }
    fprintf(log_file, "%s\n", request);
    fclose(log_file);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    int bytes_received = read(client_socket, buffer, BUFFER_SIZE);
    if (bytes_received < 0) {
        perror("Error reading from socket");
        close(client_socket);
        return;
    }

    printf("Received request:\n%s\n", buffer);
    log_request(buffer);

    // Responding to the client (browser)
    const char *response_template = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Hello, this is a C HTTP server!</h1>";
    write(client_socket, response_template, strlen(response_template));
    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);

    // Creating the socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach the socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address (IP + Port)
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }
    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accepting a connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Handling the client in a separate function
        handle_client(client_socket);
    }

    // Closing the server socket (unreachable in the current structure)
    close(server_fd);
    return 0;
}