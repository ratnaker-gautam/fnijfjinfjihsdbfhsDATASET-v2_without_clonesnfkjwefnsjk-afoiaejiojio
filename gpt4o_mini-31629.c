//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 5

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    // Greeting message
    char *greeting = "🎉 Hello! Welcome to the Happy TCP Server! 🎉\n";
    send(client_socket, greeting, strlen(greeting), 0);
    
    // Loop to receive messages from the client
    while (1) {
        memset(buffer, 0, BUFFER_SIZE); // Clear the buffer
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("🥺 Client disconnected.\n");
            break;
        }
        printf("😊 Received message from client: %s", buffer);
        
        // Echo the message back
        char response[BUFFER_SIZE];
        snprintf(response, BUFFER_SIZE, "🌈 Server says: %s", buffer);
        send(client_socket, response, strlen(response), 0);
    }
    
    close(client_socket); // Close the client socket with a smile
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create the server socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("❌ Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("🎊 Happy TCP Server Socket created successfully!\n");

    // Prepare the address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("❌ Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("😊 Server bound successfully to port %d!\n", PORT);

    // Start listening for connections
    if (listen(server_socket, BACKLOG) < 0) {
        perror("❌ Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("🎶 Server is now listening for connections...\n");

    // Accept connections in a loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("❌ Accept failed");
            continue; // Handle the next connection
        }
        printf("🎉 A happy new client has connected!\n");
        
        // Handle the client in a separate function
        handle_client(client_socket);
    }

    // Close the server socket (unreachable code in this example)
    close(server_socket);
    return 0;
}