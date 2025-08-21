//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    // Create a TCP socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }
    
    // Set socket options
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    // Create a server address structure
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);
    
    // Bind the socket to the server address structure
    if (bind(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }
    
    // Listen for incoming connections
    int listenSocket = listen(serverSocket, 5);
    if (listenSocket < 0) {
        perror("Error listening for connections");
        exit(EXIT_FAILURE);
    }
    
    // Accept a connection
    struct sockaddr_in clientAddr;
    socklen_t clientAddrLen = sizeof(clientAddr);
    int clientSocket = accept(serverSocket, (struct sockaddr *)&clientAddr, &clientAddrLen);
    if (clientSocket < 0) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }
    
    // Read the client's message
    char buffer[256];
    memset(buffer, 0, sizeof(buffer));
    int numBytes = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (numBytes < 0) {
        perror("Error reading from client");
        exit(EXIT_FAILURE);
    }
    
    // Print the client's message
    printf("Client message: %s\n", buffer);
    
    // Close the client socket
    close(clientSocket);
    
    // Close the server socket
    close(serverSocket);
    
    return 0;
}