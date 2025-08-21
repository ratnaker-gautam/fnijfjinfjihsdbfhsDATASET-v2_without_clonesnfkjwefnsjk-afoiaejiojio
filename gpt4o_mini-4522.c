//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: shape shifting
#include <stdio.h>           // For standard I/O operations
#include <stdlib.h>          // For memory allocation and general utilities
#include <string.h>          // For string operations
#include <unistd.h>          // For UNIX standard function definitions
#include <arpa/inet.h>       // For internet address family
#include <sys/types.h>       // For data types used in sockets
#include <sys/socket.h>      // For socket functionality

#define PORT 8080            // Define port number for the server
#define BUFFER_SIZE 1024     // Define buffer size for incoming requests

void respond(int new_socket) {
    char buffer[BUFFER_SIZE] = {0}; // Buffer to hold the client request
    read(new_socket, buffer, sizeof(buffer)); // Read client request
    printf("Received request:\n%s\n", buffer); // Print the request to console

    // Prepare the HTTP response
    const char *response_template =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html><body>"
        "<h1>Welcome to My Shape-Shifting Web Server!</h1>"
        "<p>You have reached the server successfully!</p>"
        "</body></html>";

    // Send the response
    send(new_socket, response_template, strlen(response_template), 0);
    printf("Response sent.\n");
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address; // Structure for server address
    int opt = 1;                // For setting options to the socket
    int addrlen = sizeof(address); // Length of address structure

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Defining the server address
    address.sin_family = AF_INET; // Internet Protocol family
    address.sin_addr.s_addr = INADDR_ANY; // Accept any incoming address
    address.sin_port = htons(PORT); // Convert to network byte order

    // Binding the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    printf("Listening on port %d...\n", PORT);

    // Main server loop
    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                                  (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Handle the request
        respond(new_socket);

        // Close the socket for the current connection
        close(new_socket);
    }

    // Close the server socket (never reached in this example)
    close(server_fd);
    return 0;
}