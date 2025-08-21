//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to process incoming requests
void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];

    // Read the request
    read(client_socket, buffer, sizeof(buffer) - 1);
    
    // Print the request for debugging purposes
    printf("Received Request:\n%s\n", buffer);

    // Prepare the response
    const char *http_response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html>"
        "<head><title>Ada Lovelace Web Server</title></head>"
        "<body>"
        "<h1>Welcome to the Ada Lovelace Web Server!</h1>"
        "<p>This is a simple C web server example.</p>"
        "</body>"
        "</html>";

    // Send the response back to the client
    write(client_socket, http_response, strlen(http_response));
    
    // Close the socket
    close(client_socket);
}

// Main function to set up the server
int main() {
    // Create a socket for the server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create socket");
        return 1;
    }

    // Define the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to the specified address and port
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return 1;
    }

    // Start listening for connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        return 1;
    }

    printf("Listening on port %d...\n", PORT);

    // The server runs indefinitely, accepting client connections
    while (1) {
        // Accept an incoming connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Accept failed");
            close(server_socket);
            return 1;
        }

        // Handle the request in a dedicated function
        handle_request(client_socket);
    }

    // Close the server socket when done (unreachable code in this infinite loop)
    close(server_socket);
    return 0;
}