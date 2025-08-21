//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/wait.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

// Function to handle client communication
void handleClient(int clientSocket) {
    char buffer[BUFFER_SIZE];
    int bytesRead;

    while ((bytesRead = read(clientSocket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytesRead] = '\0';  // Null-terminate the received string
        printf("Client: %s", buffer);

        // Sending back the message to the client
        write(clientSocket, buffer, bytesRead);
    }

    if (bytesRead == 0) {
        printf("Client disconnected.\n");
    } else {
        perror("Read Error");
    }

    close(clientSocket);
    exit(0); // Exit the child process
}

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addrLen = sizeof(clientAddr);

    // Create socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("Socket Creation Failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;  // Bind to all available interfaces
    serverAddr.sin_port = htons(PORT);          // Convert to network byte order

    // Bind the socket
    if (bind(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Bind Failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    // Start listening for clients
    if (listen(serverSocket, MAX_CLIENTS) < 0) {
        perror("Listen Failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    printf("Chat Server Started! Waiting for clients to connect...\n");

    // Accept clients in a loop
    while (1) {
        clientSocket = accept(serverSocket, (struct sockaddr *)&clientAddr, &addrLen);
        if (clientSocket < 0) {
            perror("Accept Failed");
            continue;
        }

        printf("Client connected!\n");

        // Fork a child process to handle the client
        if (fork() == 0) {
            // Child process
            close(serverSocket);  // Close the listening socket in the child
            handleClient(clientSocket);
        } else {
            // Parent process
            close(clientSocket);  // Close the client socket in the parent
        }

        // Clean up terminated child processes
        waitpid(-1, NULL, WNOHANG);
    }

    // Cleanup (not reached in this version)
    close(serverSocket);
    return 0;
}