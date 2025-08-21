//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

// Server's IP address
#define SERVER_IP "127.0.0.1"

// Server's port number
#define PORT 8080

// Maximum buffer size for messages
#define MAX_BUFFER_SIZE 1024

int main() {
    // Step into the exciting world of sockets! Yay!
    int serverSocket, clientSocket, clientLength;
    struct sockaddr_in serverAddress, clientAddress;
    char buffer[MAX_BUFFER_SIZE];

    // First, brave adventurer, let's create the mighty server socket!
    if ((serverSocket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        // Oh no, something went wrong! Let's cry out!
        perror("Error creating server socket");
        return EXIT_FAILURE;
    }

    // Let's prepare our server's humble abode. It's in AF_INET realm, at PORT, and waits for adventurers.
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = inet_addr(SERVER_IP);
    serverAddress.sin_port = htons(PORT);

    // Bind the socket to its address. Like a ship docking at a port!
    if (bind(serverSocket, (struct sockaddr *) &serverAddress, sizeof(serverAddress)) < 0) {
        // Oh no, we couldn't dock! Let's shout it out!
        perror("Error binding server socket");
        return EXIT_FAILURE;
    }

    // Time to listen for eager clients, up to five at a time!
    if (listen(serverSocket, 5) < 0) {
        // Oh no, we can't hear the clients! Let's lament!
        perror("Error listening for clients");
        return EXIT_FAILURE;
    }

    // Loop forever, waiting for clients to stumble upon us.
    while (1) {
        // Accept a client connection. A knight has arrived!
        clientLength = sizeof(clientAddress);
        if ((clientSocket = accept(serverSocket, (struct sockaddr *) &clientAddress, &clientLength)) < 0) {
            // Oh no, we couldn't accept the client! Let's wail!
            perror("Error accepting client");
            continue;
        }

        // Read a message from the client. What adventure awaits?
        int bytesRead = recv(clientSocket, buffer, MAX_BUFFER_SIZE, 0);
        if (bytesRead < 0) {
            // Oh no, we couldn't read the message! Let's weep!
            perror("Error receiving message from client");
            close(clientSocket);
            continue;
        }

        // Echo the message back to the client. Let their words be heard!
        int bytesSent = send(clientSocket, buffer, bytesRead, 0);
        if (bytesSent < 0) {
            // Oh no, we couldn't send the message! Let's wail!
            perror("Error sending message to client");
            close(clientSocket);
            continue;
        }

        // Close the client connection. May their adventures continue!
        close(clientSocket);
    }

    // Close the server socket. Our quest has ended.
    close(serverSocket);

    return EXIT_SUCCESS;
}