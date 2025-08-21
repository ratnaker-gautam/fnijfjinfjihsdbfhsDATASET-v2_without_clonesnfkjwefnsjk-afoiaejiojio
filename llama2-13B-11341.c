//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to store client information
typedef struct {
    int sock;
    char name[50];
} client_t;

// Function to handle client connection
void handle_client(int sock) {
    char buffer[50];
    printf("New client connected...\n");

    // Receive name from client
    read(sock, buffer, 50);
    printf("Client name: %s\n", buffer);

    // Send greeting message to client
    send(sock, "Hello, client!", 13, 0);

    // Wait for client to send message
    recv(sock, buffer, 50, 0);
    printf("Client message: %s\n", buffer);

    // Send response message to client
    send(sock, "Thanks for your message!", 14, 0);

    // Close client connection
    close(sock);
}

// Function to handle server loop
void handle_server() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(struct sockaddr_in);

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind server address to port
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Accept incoming connection
    int client_sock = accept(sock, (struct sockaddr *)NULL, &client_len);

    // Handle client connection
    handle_client(client_sock);

    // Close server socket
    close(sock);
}

int main() {
    // Create server socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    // Set up server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind server address to port
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Handle server loop
    handle_server();

    // Close server socket
    close(sock);

    return 0;
}