//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define ALLOWED_IP "127.0.0.1"

// Function to check if the incoming IP address is allowed
int is_ip_allowed(const char *client_ip) {
    return strcmp(client_ip, ALLOWED_IP) == 0;
}

// Function to handle incoming connections
void handle_connection(int new_socket, struct sockaddr_in *client_addr) {
    char buffer[BUFFER_SIZE] = {0};
    char client_ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &(client_addr->sin_addr), client_ip, sizeof(client_ip));
    
    printf("Connection attempt from: %s\n", client_ip);
    
    // Check if the incoming IP is allowed
    if (!is_ip_allowed(client_ip)) {
        printf("Connection denied from: %s\n", client_ip);
        close(new_socket);
        return; // Deny the connection
    }

    printf("Connection accepted from: %s\n", client_ip);
    
    // Read data from socket
    int valread = read(new_socket, buffer, BUFFER_SIZE);
    printf("Received: %s\n", buffer);

    // Respond to client
    const char *response = "Hello, you are connected to the firewall!";
    send(new_socket, response, strlen(response), 0);
    printf("Response sent.\n");

    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Listen on any IP
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    printf("Firewall listening on port %d...\n", PORT);

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Main loop to accept incoming connections
    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            perror("accept failed");
            continue; // Go back to listening if accept fails
        }

        // Handle the connection in a separate function
        handle_connection(new_socket, &address);
    }

    // Close the server socket
    close(server_fd);
    return 0;
}