//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to handle errors
void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Function to generate an HTML response
void generate_response(char *buffer) {
    const char *headers = "HTTP/1.1 200 OK\r\n"
                          "Content-Type: text/html\r\n"
                          "Connection: keep-alive\r\n"
                          "\r\n";
    const char *body = "<html><head><title>Simple C Web Server</title>"
                       "</head><body><h1>Welcome to My Introspective Server!</h1>"
                       "<p>This server reflects upon its existence with every request.</p>"
                       "<p>Server Name: Simple C Web Server</p>"
                       "<p>Port: 8080</p>"
                       "</body></html>";

    sprintf(buffer, "%s%s", headers, body);
}

// The main function - Server Logic
int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("Socket failed");
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("Setsockopt failed");
    }
    
    // Define the server address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Binding the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("Bind failed");
    }
    
    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        error("Listen failed");
    }
    
    printf("Server is listening on port %d...\n", PORT);

    // Main loop: Accept and serve requests
    while (1) {
        // Accept incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, \
            (socklen_t*)&addrlen)) < 0) {
            error("Accept failed");
        }

        // Clear buffer and read request
        memset(buffer, 0, BUFFER_SIZE);
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received request:\n%s\n", buffer); // Print the request to the console

        // Generate response
        char response[BUFFER_SIZE];
        generate_response(response);
        
        // Send response back to the client
        write(new_socket, response, strlen(response));
        printf("Response sent:\n%s\n", response); // Print the response to the console

        // Close the socket
        close(new_socket);
    }

    // Close the server socket (this point is never reached in the current loop)
    close(server_fd);
    return 0;
}