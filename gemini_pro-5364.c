//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#define PORT 8080
#define MAXCONNECTIONS 10

// Global variables
int serverSocket;
struct sockaddr_in serverAddress;
socklen_t serverAddrLen;
int clientSockets[MAXCONNECTIONS];
pthread_t clientThreads[MAXCONNECTIONS];
pthread_mutex_t lock;

// Function to handle client connections
void *handleClient(void *arg) {
    int clientSocket = *(int *)arg;
    char buffer[1024];

    // Receive log message from client
    int recvSize = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (recvSize > 0) {
        // Parse log message
        char *timestamp = strtok(buffer, " ");
        char *level = strtok(NULL, " ");
        char *message = strtok(NULL, "\0");

        // Print log message
        printf("[%s] [%s] %s\n", timestamp, level, message);
    }

    // Close client socket
    close(clientSocket);
    return NULL;
}

// Main function
int main() {
    // Create server socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("Could not create server socket");
        return -1;
    }

    // Set server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind server socket to address
    int bindStatus = bind(serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress));
    if (bindStatus < 0) {
        perror("Could not bind server socket to address");
        return -1;
    }

    // Listen for client connections
    int listenStatus = listen(serverSocket, MAXCONNECTIONS);
    if (listenStatus < 0) {
        perror("Could not listen for client connections");
        return -1;
    }

    // Initialize mutex
    pthread_mutex_init(&lock, NULL);

    // Accept client connections in a loop
    while (1) {
        // Accept client connection
        int clientSocket = accept(serverSocket, (struct sockaddr *)&serverAddress, &serverAddrLen);
        if (clientSocket < 0) {
            perror("Could not accept client connection");
            continue;
        }

        // Create thread to handle client connection
        pthread_mutex_lock(&lock);
        for (int i = 0; i < MAXCONNECTIONS; i++) {
            if (clientSockets[i] == 0) {
                clientSockets[i] = clientSocket;
                pthread_create(&clientThreads[i], NULL, handleClient, &clientSockets[i]);
                break;
            }
        }
        pthread_mutex_unlock(&lock);
    }

    // Close server socket
    close(serverSocket);

    return 0;
}