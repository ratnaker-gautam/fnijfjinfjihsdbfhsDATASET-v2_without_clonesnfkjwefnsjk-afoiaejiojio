//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    int server_fd, new_socket, opt = 1;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("Socket failed");
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error_handling("Set socket options failed");
    }

    // Setting up the address struct
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error_handling("Bind failed");
    }

    // Start listening for connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        error_handling("Listen failed");
    }

    printf("Server listening on port %d\n", PORT);
    
    while (1) {
        // Accepting new connections
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            error_handling("Accept failed");
        }
        
        // Welcome message
        char *welcome_msg = "Welcome to the server!\n";
        send(new_socket, welcome_msg, strlen(welcome_msg), 0);
        
        printf("New connection accepted.\n");
        
        // Receiving messages from client
        while (1) {
            int valread = read(new_socket, buffer, BUFFER_SIZE);
            if (valread < 1) break; // Break if client disconnects
            buffer[valread] = '\0';
            
            printf("Client: %s\n", buffer);
            send(new_socket, buffer, strlen(buffer), 0); // Echo back
        }

        close(new_socket); // Close current client's socket
        printf("Client disconnected.\n");
    }

    return 0;
}