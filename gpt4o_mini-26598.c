//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_size;
    char buffer[BUFFER_SIZE];
    
    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error_handling("Socket creation failed! You have no luck!");
    } else {
        printf("Socket created successfully! Phew! What a relief!\n");
    }

    // Initialize server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Binding failed! Oh no, a disaster!");
    } else {
        printf("Binding done! What a twist of fate!\n");
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        error_handling("Listening failed! Can it get any worse?");
    } else {
        printf("Listening... Okay, just hold your horses!\n");
    }

    client_addr_size = sizeof(client_addr);
    
    // Accept a client connection
    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_size);
    if (client_socket < 0) {
        error_handling("Client connection failed! Are you serious?");
    } else {
        printf("Connected with client! What an unexpected twist!\n");
    }

    // Communicating with the client
    while (1) {
        memset(buffer, 0, BUFFER_SIZE); // Clear the buffer to prevent shocks
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_received < 0) {
            error_handling("Receiving failed! This can't be true!");
            break; // Break loop on failure
        } else if (bytes_received == 0) {
            printf("Client disconnected... I can't take it anymore!\n");
            break; // Client disconnected
        }

        printf("Client says: %s\n", buffer);
        
        // Shocked response back to client
        strcat(buffer, " - A shocking reply! 😱");
        
        int bytes_sent = send(client_socket, buffer, strlen(buffer), 0);
        if (bytes_sent < 0) {
            error_handling("Sending failed! This is the end!");
            break; // Break on send failure
        }
    }

    // Closing sockets
    close(client_socket);
    close(server_socket);
    printf("Server shutting down... I can't believe it's over!\n");
    
    return 0;
}