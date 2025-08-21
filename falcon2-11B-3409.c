//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to handle client request
void handleRequest(int clientSocket) {
    char buffer[256];
    
    // Read client request
    bzero(buffer, sizeof(buffer));
    int numBytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    
    // Print client request
    printf("Client request: %s\n", buffer);
    
    // Send response
    bzero(buffer, sizeof(buffer));
    sprintf(buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>");
    int numBytesWritten = write(clientSocket, buffer, strlen(buffer));
    
    // Close connection
    close(clientSocket);
}

// Main function
int main() {
    int serverSocket, clientSocket;
    
    // Create socket
    if ((serverSocket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }
    
    // Set socket options
    int optval = 1;
    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        exit(1);
    }
    
    // Set socket address
    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(8080);
    
    // Bind socket
    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == -1) {
        perror("bind");
        exit(1);
    }
    
    // Listen for connections
    if (listen(serverSocket, 5) == -1) {
        perror("listen");
        exit(1);
    }
    
    // Accept client connections
    while (1) {
        struct sockaddr_in clientAddress;
        socklen_t clientAddressSize = sizeof(clientAddress);
        
        // Accept client connection
        if ((clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddress, &clientAddressSize)) == -1) {
            perror("accept");
            exit(1);
        }
        
        // Handle client request
        handleRequest(clientSocket);
    }
    
    // Close socket
    close(serverSocket);
    return 0;
}