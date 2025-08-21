//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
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

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Forcefully attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("setsockopt");
    }
    
    // Define the server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("bind failed");
    }
    
    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        error("listen");
    }
    
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            error("accept");
        }
        
        printf("Connected to client\n");

        // Receive and echo messages
        int valread;
        while ((valread = read(new_socket, buffer, BUFFER_SIZE)) > 0) {
            printf("Received: %s", buffer);
            send(new_socket, buffer, valread, 0);
            memset(buffer, 0, BUFFER_SIZE);  // Clear buffer for next message
        }

        if (valread == 0) {
            printf("Client disconnected\n");
        } else if (valread < 0) {
            error("read");
        }
        
        close(new_socket);
    }

    close(server_fd);
    return 0;
}