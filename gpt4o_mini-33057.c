//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080 // Port number
#define BUFFER_SIZE 1024 // Buffer size for data

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    // Variables for server setup
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("setsockopt failed");
    }

    // Define server address
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Accept any incoming interface
    address.sin_port = htons(PORT); // Port number

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("bind failed");
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        error("listen failed");
    }

    printf("Echo server is running on port %d...\n", PORT);

    // Infinite loop to accept and handle client connections
    while (1) {
        // Accept incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            error("accept failed");
        }

        printf("Connection established with client...\n");

        // Receive data from client
        int read_size;
        while ((read_size = read(new_socket, buffer, BUFFER_SIZE)) > 0) {
            buffer[read_size] = '\0'; // Null-terminate the buffer
            printf("Received message: \"%s\"\n", buffer);

            // Send the same message back (echo)
            send(new_socket, buffer, strlen(buffer), 0);
            printf("Echoed message: \"%s\"\n", buffer);
        }

        // Close the connection
        close(new_socket);
        printf("Client disconnected.\n");
    }

    // Close server socket (unreachable code, but good practice)
    close(server_fd);
    return 0;
}