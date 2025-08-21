//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: introspective
#include <stdio.h>        // Standard I/O library for printf
#include <stdlib.h>       // Standard library for memory allocation and process control
#include <string.h>       // String manipulation functions
#include <unistd.h>      // Unix standard functions (for close)
#include <arpa/inet.h>   // For Internet addresses
#include <sys/socket.h>  // For socket handling

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Structure to hold client information
typedef struct {
    int socket;
    struct sockaddr_in address;
    int addr_len;
    int message_count;  // Track the number of messages sent by the client
} Client;

// Function to handle incoming client connections and echo messages
void handle_client(Client client) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    printf("Client connected from %s:%d\n", inet_ntoa(client.address.sin_addr), ntohs(client.address.sin_port));
    
    // Clear the buffer
    memset(buffer, 0, BUFFER_SIZE);
    
    // Echo loop
    while ((bytes_read = read(client.socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer
        client.message_count++;  // Increment message count for the client
        printf("Received from client [%s]: %s", inet_ntoa(client.address.sin_addr), buffer);
        
        // Echo the received message back to the client
        send(client.socket, buffer, bytes_read, 0);
        memset(buffer, 0, BUFFER_SIZE); // Clear the buffer for the next message
    }

    printf("Client %s:%d disconnected. Messages received: %d\n", 
           inet_ntoa(client.address.sin_addr), 
           ntohs(client.address.sin_port), 
           client.message_count);
           
    // Close the client socket when done
    close(client.socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Configure server address (IPv4, TCP)
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Listen on any IP address
    address.sin_port = htons(PORT); // Convert to network byte order

    // Bind the socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    // Server loop to accept connections
    while (1) {
        // Accept an incoming client connection
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            perror("Accept failed");
            continue; // Continue to accept other connections
        }

        // Create a new client structure
        Client client;
        client.socket = new_socket;
        client.address = address;
        client.addr_len = addrlen;
        client.message_count = 0; // Initialize message count

        // Handle the client in a new context
        handle_client(client);
    }

    // Clean up and close the server socket
    close(server_fd);
    return 0;
}