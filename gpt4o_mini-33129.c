//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handleError(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    const char *hello = "Greetings, paranoid soul! Your connection is noted.";

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        handleError("Socket creation failed");
    }
    
    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        handleError("Set socket options failed");
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Accept any incoming connections
    address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        handleError("Bind Failed");
    }
    
    // Listen on the socket
    if (listen(server_fd, 3) < 0) {
        handleError("Listen failed");
    }

    printf("Server is running on port %d...\n", PORT);

    while (1) {
        // Accept incoming connections
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            handleError("Accept failed");
        }

        printf("Connection accepted from %s:%d\n", 
               inet_ntoa(address.sin_addr), 
               ntohs(address.sin_port));

        // Read data from the client
        memset(buffer, 0, BUFFER_SIZE); // Clear buffer
        int read_bytes = read(new_socket, buffer, BUFFER_SIZE);
        if (read_bytes < 0) {
            handleError("Read failed");
        }

        // Print received data, but don't trust it!
        printf("Received from client: %s\n", buffer);
        if (strstr(buffer, "malicious") != NULL) {
            printf("Warning: Malicious content detected!\n");
            close(new_socket);
            continue; // Do not respond to this client
        }

        // Send a response
        send(new_socket, hello, strlen(hello), 0);
        printf("Response sent to client.\n");

        // Close the socket for this client connection
        close(new_socket);
    }

    // Close the server socket (never reached in this example)
    close(server_fd);
    return 0;
}