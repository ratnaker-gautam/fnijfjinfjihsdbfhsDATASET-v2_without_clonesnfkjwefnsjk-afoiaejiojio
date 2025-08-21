//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the server address and port
#define SERVER_ADDRESS "127.0.0.1"
#define SERVER_PORT 8080

// Function to receive data from the client
void receiveData(int clientSocket) {
    int n;
    char buffer[256];

    // Receive data from the client
    while ((n = recv(clientSocket, buffer, 256, 0)) > 0) {
        // Print received data
        printf("Received data from client: %s\n", buffer);
    }

    // Close the client socket
    close(clientSocket);
}

int main() {
    // Create a socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Set socket options
    int yes = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int));

    // Prepare the server address and port
    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);
    serverAddress.sin_port = htons(SERVER_PORT);

    // Bind the server socket to the address and port
    if (bind(serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) == -1) {
        perror("Error binding socket");
        exit(1);
    }

    // Start listening for incoming connections
    if (listen(serverSocket, 3) == -1) {
        perror("Error listening on socket");
        exit(1);
    }

    // Accept incoming connections
    int clientSocket;
    while ((clientSocket = accept(serverSocket, NULL, NULL))!= -1) {
        // Print accepted connection
        printf("Accepted connection from client\n");

        // Receive data from the client
        receiveData(clientSocket);

        // Close the client socket
        close(clientSocket);
    }

    // Close the server socket
    close(serverSocket);

    return 0;
}