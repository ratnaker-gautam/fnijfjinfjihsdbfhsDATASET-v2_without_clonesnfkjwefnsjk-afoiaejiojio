//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, sizeof(buffer) - 1);
    
    // Displaying the request for debugging purposes
    printf("Received request:\n%s\n", buffer);
    
    // Prepare a simple HTML response
    const char *response_header = "HTTP/1.1 200 OK\r\n"
                                  "Content-Type: text/html\r\n"
                                  "Connection: close\r\n\r\n";
    const char *response_body = "<html><body><h1>Welcome to My Simple Web Server!</h1>"
                                 "<p>This is a static HTML response.</p></body></html>";

    // Send the response
    write(client_socket, response_header, strlen(response_header));
    write(client_socket, response_body, strlen(response_body));
    
    close(client_socket); // Close the client socket
}

void signal_handler(int sig) {
    if (sig == SIGCHLD) {
        // Reap child processes
        while (waitpid(-1, NULL, WNOHANG) > 0);
    }
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_socket, 10);
    printf("Server is listening on port %d...\n", PORT);

    // Register signal handler to clean up zombie processes
    signal(SIGCHLD, signal_handler);

    while (1) {
        // Accept a connection
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Continue accepting other connections
        }

        // Fork a child process to handle the request
        if (fork() == 0) {
            // This is the child process
            close(server_socket); // Child doesn't need the listener socket
            handle_request(client_socket);
            exit(0); // Child process should exit after serving the request
        } else {
            // Parent process
            close(client_socket); // Parent doesn't need the client socket
        }
    }

    // Close the server socket
    close(server_socket);
    return 0;
}