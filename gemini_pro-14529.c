//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9001

int main() {
    // Variables for server and client
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addrSize;

    // Buffer for messages
    char buffer[1024];

    // Create the server socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("Error creating server socket");
        exit(1);
    }

    // Set up the server address
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind the server socket to the address
    if (bind(serverSocket, (struct sockaddr *) &serverAddr, sizeof(serverAddr)) < 0) {
        perror("Error binding server socket");
        exit(1);
    }

    // Listen for connections
    if (listen(serverSocket, 5) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    // Accept a connection
    addrSize = sizeof(clientAddr);
    clientSocket = accept(serverSocket, (struct sockaddr *) &clientAddr, &addrSize);
    if (clientSocket < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive a message from the client
    recv(clientSocket, buffer, sizeof(buffer), 0);

    // Process the message

    // Send a response to the client
    send(clientSocket, "Elementary, my dear Watson", strlen("Elementary, my dear Watson"), 0);

    // Close the client socket
    close(clientSocket);

    // Close the server socket
    close(serverSocket);

    return 0;
}