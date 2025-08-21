//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: shape shifting
// Shift into the socket dimension!

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

// Define the socket shapes
int clientSocket, serverSocket;
struct sockaddr_in serverAddress, clientAddress;

// Create the server socket
void serverShape() {
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1) {
        perror("Error creating server socket");
        exit(1);
    }

    // Set up the server address
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) == -1) {
        perror("Error binding server socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(serverSocket, 5) == -1) {
        perror("Error listening for incoming connections");
        exit(1);
    }
    
    // Morph into the client shape
    clientShape();
}

// Create the client socket
void clientShape() {
    // Set up the client address
    memset(&clientAddress, 0, sizeof(clientAddress));
    clientAddress.sin_family = AF_INET;
    clientAddress.sin_port = htons(8080);
    clientAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(clientSocket, (struct sockaddr *)&clientAddress, sizeof(clientAddress)) == -1) {
        perror("Error connecting to server");
        exit(1);
    }
    
    // Morph into the server shape
    serverShape();
}

int main() {
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == -1) {
        perror("Error creating client socket");
        exit(1);
    }

    serverShape();

    return 0;
}