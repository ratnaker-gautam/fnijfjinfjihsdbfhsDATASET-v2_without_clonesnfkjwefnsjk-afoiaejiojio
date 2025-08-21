//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

/* Function to report and handle errors */
void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

/* Function to setup a socket and return its file descriptor */
int setup_server_socket() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        handle_error("Socket Failed");
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        handle_error("Set socket options failed");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        handle_error("Bind Failed");
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        handle_error("Listen Failed");
    }

    return server_fd;
}

/* Function to handle communication with a client */
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(client_socket, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0'; // Null terminate the string
        printf("Client: %s", buffer);
        
        // Echo message back to client
        send(client_socket, buffer, bytes_read, 0);
    }

    if (bytes_read < 0) {
        handle_error("Read Failed");
    }

    printf("Client disconnected.\n");
    close(client_socket);
}

/* Main server function */
int main() {
    int server_fd, client_socket;
    struct sockaddr_in client_address;
    socklen_t addr_len = sizeof(client_address);

    server_fd = setup_server_socket();
    printf("Server is running on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&client_address, &addr_len)) < 0) {
            handle_error("Accept Failed");
        }

        printf("New client connected.\n");

        // Handle the client communication in a dedicated fashion
        handle_client(client_socket);
    }

    // Cleanup
    close(server_fd);
    return 0;
}