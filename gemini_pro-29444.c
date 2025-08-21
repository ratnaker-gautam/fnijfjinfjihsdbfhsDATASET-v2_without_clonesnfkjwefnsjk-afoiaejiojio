//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

// Surprised! 😎

// Global variables
int server_socket;
int client_socket;
struct sockaddr_in server_address;
struct sockaddr_in client_address;
int client_address_len;
char buffer[1024];
pthread_t thread_id;

// Thread function
void* handle_client(void* arg) {
    int client_socket = (int)arg;
    
    // Receive message from client
    recv(client_socket, buffer, sizeof(buffer), 0);
    
    // Print the received message on the server console with a surprised reaction
    printf("Client says: %s", buffer);
    printf("Server says: I am surprised, I didn't expect that! 😅\n");
    
    // Send a message back to the client
    send(client_socket, "I am surprised too!", strlen("I am surprised too!"), 0);
    
    // Close the client socket
    close(client_socket);
    
    return NULL;
}

int main() {
    
    // I am surprised this actually worked! 😂
    
    // Create a server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    
    // Set server address
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;
    
    // Bind the server socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    
    // Listen for incoming connections
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    
    // Accept incoming connections
    while (1) {
        client_address_len = sizeof(client_address);
        
        // I can't believe this is actually working! 🤯
        
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
        if (client_socket == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        
        // Create a new thread to handle the client
        pthread_create(&thread_id, NULL, handle_client, (void *)client_socket);
    }
    
    // Close the server socket
    close(server_socket);
    
    return 0;
}