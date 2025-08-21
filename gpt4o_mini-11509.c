//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Clear the buffer
    memset(buffer, 0, BUFFER_SIZE);

    // Receive the data from the client
    bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received < 0) {
        error("Error in recv");
    }

    printf("Server received: %s\n", buffer);
    
    // Create a response
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), "Server Response: Received your message '%s'", buffer);

    // Send the response back to the client
    if (send(client_socket, response, strlen(response), 0) < 0) {
        error("Error in send");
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
        error("Error opening socket");
    }

    // Set up the server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error on binding");
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        error("Error on listening");
    }
    
    printf("Server is running on port %d\n", PORT);

    // Main loop to accept clients
    while (1) {
        printf("Waiting for a new client...\n");
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            error("Error on accept");
        }

        printf("Accepted connection from client\n");
        handle_client(client_socket);
    }

    // Close the server socket (this code is never reached in the infinite loop above)
    close(server_socket);
    return 0;
}