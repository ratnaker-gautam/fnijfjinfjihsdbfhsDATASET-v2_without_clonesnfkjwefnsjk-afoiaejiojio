//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;
    char request[BUFFER_SIZE];
    
    // Receive request from client
    memset(buffer, 0, BUFFER_SIZE);
    bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    strncpy(request, buffer, bytes_received);
    
    // Forward request to server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    send(server_socket, request, strlen(request), 0);
    
    // Receive response from server
    memset(buffer, 0, BUFFER_SIZE);
    bytes_received = recv(server_socket, buffer, BUFFER_SIZE, 0);
    
    // Forward response to client
    send(client_socket, buffer, bytes_received, 0);
    
    // Close sockets
    close(client_socket);
    close(server_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 5);
    
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        printf("Client connected\n");
        handle_client(client_socket);
    }
    
    return 0;
}