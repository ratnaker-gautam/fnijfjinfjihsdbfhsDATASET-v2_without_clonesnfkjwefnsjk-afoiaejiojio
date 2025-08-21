//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void start_chat(int new_socket) {
    char buffer[BUFFER_SIZE];
    int valread;

    printf("🎉 Welcome to the Happy Chat Room! 🎉\n");
    printf("💬 Type your messages and have fun chatting! 💬\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        valread = read(new_socket, buffer, BUFFER_SIZE);
        
        if (valread <= 0) {
            printf("👋 Disconnected! Come back soon! 👋\n");
            break;
        }
        
        buffer[valread] = '\0';  // Null-terminate the string
        printf("🗨️ Client: %s\n", buffer);
        
        printf("✏️ You: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        send(new_socket, buffer, strlen(buffer), 0);
        
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("🔚 Chat ended. Bye bye! 🔚\n");
            break;
        }
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("👀 Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("👀 Error setting options");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    address.sin_port = htons(PORT);
    
    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("👀 Error in binding");
        exit(EXIT_FAILURE);
    }
    
    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("👀 Error in listen");
        exit(EXIT_FAILURE);
    }
    
    printf("🎈 Server is ready and listening on port %d 🎈\n", PORT);
    
    // Accept incoming connections
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                                  (socklen_t*)&addrlen)) < 0) {
            perror("👀 Error in accept");
            exit(EXIT_FAILURE);
        }
        
        printf("🌟 New client connected! 🌟\n");
        start_chat(new_socket);
        
        close(new_socket);
        printf("🙁 Client disconnected. Awaiting new clients... 🙁\n");
    }
    
    return 0; // This line is never reached
}