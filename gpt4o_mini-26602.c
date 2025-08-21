//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: happy
// happy_chat_server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 256

void happy_print(const char* str) {
    printf("\033[1;32m%s\033[0m\n", str); // Print in green
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    happy_print("😊 Starting Happy Chat Server...");

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("🔴 Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("🔴 Set socket options");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("🔴 Bind failed");
        exit(EXIT_FAILURE);
    }
    happy_print("💚 Successfully bound to port!");

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("🔴 Listen failed");
        exit(EXIT_FAILURE);
    }
    happy_print("💚 Waiting for connections...");

    // Accept a connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("🔴 Accept failed");
        exit(EXIT_FAILURE);
    }
    happy_print("😊 A happy client has connected!");

    char buffer[BUFFER_SIZE] = {0};
    
    // Communication loop
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        
        // Read message from the client
        int valread = read(new_socket, buffer, BUFFER_SIZE);
        
        if (valread <= 0) {
            happy_print("🔴 Client disconnected! Ending chat.");
            break;
        }

        printf("Client: %s\n", buffer);
        
        // Respond back
        char response[BUFFER_SIZE];
        sprintf(response, "😊 Server got your message: %s", buffer);
        send(new_socket, response, strlen(response), 0);
    }

    close(new_socket);
    close(server_fd);
    return 0;
}