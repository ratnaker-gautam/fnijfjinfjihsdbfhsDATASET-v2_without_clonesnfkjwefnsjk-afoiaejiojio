//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define HTML_HEADER "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, BUFFER_SIZE - 1);
    
    // Respond to an HTTP GET request for the root endpoint.
    if (strstr(buffer, "GET / HTTP/1.1")) {
        const char *response = HTML_HEADER "<html><body><h1>Welcome to My Simple Web Server</h1><p>Current Date and Time: ";
        char time_buffer[64];
        time_t now = time(NULL);
        struct tm *tm_info = localtime(&now);
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        
        // Create a complete response 
        char *full_response = malloc(strlen(response) + strlen(time_buffer) + strlen("</p></body></html>") + 1);
        sprintf(full_response, "%s%s</p></body></html>", response, time_buffer);
        
        // Send the response
        write(client_socket, full_response, strlen(full_response));
        free(full_response);
    } else {
        // Handle 404 Not Found response
        const char *not_found_response = "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<html><body><h1>404 Not Found</h1></body></html>";
        write(client_socket, not_found_response, strlen(not_found_response));
    }
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    // Create the socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);
    
    // Main loop to accept and handle client connections
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;  // Continue to accept next client
        }

        handle_client(client_socket);
    }

    // Close the server socket (unreachable code in this basic example)
    close(server_socket);
    return 0; 
}