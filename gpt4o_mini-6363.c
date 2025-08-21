//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Setting options for the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setting socket options failed");
        exit(EXIT_FAILURE);
    }

    // Preparing the sockaddr_in structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("🌟 Server is ready and listening on port %d 🌟\n", PORT);

    // Accepting an incoming connection
    if ((client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Accepting connection failed");
        exit(EXIT_FAILURE);
    }

    printf("🤝 A grateful client connected! 🤝\n");

    // Receiving a message from the client
    read(client_fd, buffer, BUFFER_SIZE);
    printf("📥 Received from client: %s\n", buffer);

    // Sending a response back to the client
    const char *message = "🌼 Thank you for your message!";
    send(client_fd, message, strlen(message), 0);
    printf("📤 Sent to client: %s\n", message);
    
    // Closing the connection
    close(client_fd);
    close(server_fd);
    printf("🌟 Server shutting down. Goodbye! 🌟\n");
    
    return 0;
}