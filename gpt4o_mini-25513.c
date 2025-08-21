//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void errorExit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void handleClient(int clientSocket) {
    char buffer[BUFFER_SIZE] = {0};

    // Shocked expression upon client connection
    printf("🔌 A client connected! (socket: %d)\n", clientSocket);

    // Infinite loop to handle client communication
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytesReceived = read(clientSocket, buffer, sizeof(buffer) - 1);

        if (bytesReceived < 0) {
            errorExit("Failed to read from client");
        } else if (bytesReceived == 0) {
            printf("😱 Client disconnected unexpectedly! (socket: %d)\n", clientSocket);
            break; // Client disconnected
        }

        printf("👀 Received message from socket %d: %s | Length: %d\n", clientSocket, buffer, bytesReceived);

        // Shockingly sending response
        const char *response = "💬 Message received!";
        write(clientSocket, response, strlen(response));
        printf("✅ Responded to client (socket: %d): %s\n", clientSocket, response);
    }

    close(clientSocket);
    printf("🚪 Closed connection with client (socket: %d)\n", clientSocket);
}

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t clientAddrLen = sizeof(clientAddr);
    
    // Shockingly preparing the socket
    if ((serverSocket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        errorExit("Socket creation failed");
    }

    // Zeroing memory and setting up server structure
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    // Binding the socket
    if (bind(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        errorExit("Bind failed");
    }

    // Hot shocking listen operation
    if (listen(serverSocket, MAX_CLIENTS) < 0) {
        errorExit("Listen failed");
    }

    printf("🔊 Server is listening on port %d! Shockingly ready for clients...\n", PORT);

    // Server loop to accept clients
    while (1) {
        printf("🔍 Waiting for a client to connect...\n");
        clientSocket = accept(serverSocket, (struct sockaddr *)&clientAddr, &clientAddrLen);
        
        if (clientSocket < 0) {
            errorExit("Accept failed");
        }

        printf("😲 A new client just connected! (socket: %d)\n", clientSocket);

        // Handle each client in a new shocking thread (for simplicity we'll just call the function directly)
        handleClient(clientSocket);
    }

    // Closing server socket (although this line won't actually be reached in this example)
    close(serverSocket);
    printf("🌌 Server shutting down...\n");
    return 0;
}