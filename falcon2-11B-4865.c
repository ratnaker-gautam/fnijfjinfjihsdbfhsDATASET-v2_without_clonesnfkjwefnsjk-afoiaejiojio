//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <netdb.h>

#define MAX_BUF_SIZE 1024

int main() {
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        printf("Failed to create socket\n");
        return 1;
    }
    
    // Create a server address structure
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    
    // Bind the socket to the address
    if (bind(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Failed to bind socket\n");
        return 1;
    }
    
    // Listen for incoming connections
    listen(socket_fd, 5);
    
    while (1) {
        // Accept a connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_fd = accept(socket_fd, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_fd < 0) {
            printf("Failed to accept connection\n");
            return 1;
        }
        
        // Receive data from the client
        char buffer[MAX_BUF_SIZE];
        int bytes_read = recv(client_fd, buffer, MAX_BUF_SIZE, 0);
        if (bytes_read <= 0) {
            printf("Failed to receive data\n");
            close(client_fd);
            continue;
        }
        
        // Print the received data
        printf("Received data: %s\n", buffer);
        
        // Send data back to the client
        strcpy(buffer, "Hello, client!");
        bytes_read = send(client_fd, buffer, strlen(buffer), 0);
        if (bytes_read < 0) {
            printf("Failed to send data\n");
            close(client_fd);
            continue;
        }
        
        // Close the client connection
        close(client_fd);
    }
    
    close(socket_fd);
    return 0;
}