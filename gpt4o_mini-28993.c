//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define BUFFER_SIZE 1024

int clientSockets[MAX_CLIENTS];
pthread_mutex_t clientsMutex = PTHREAD_MUTEX_INITIALIZER;

void *handleClient(void *clientSocket) {
    int sock = *(int *)clientSocket;
    char buffer[BUFFER_SIZE];
    
    while (1) {
        int bytesRead = read(sock, buffer, sizeof(buffer) - 1);
        
        if (bytesRead <= 0) {
            break; // Client has disconnected
        }
        
        buffer[bytesRead] = '\0';
        printf("Received: %s\n", buffer);
        
        // Broadcast message to all other clients
        pthread_mutex_lock(&clientsMutex);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clientSockets[i] != 0 && clientSockets[i] != sock) {
                write(clientSockets[i], buffer, bytesRead);
            }
        }
        pthread_mutex_unlock(&clientsMutex);
    }
    
    close(sock);
    pthread_mutex_lock(&clientsMutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clientSockets[i] == sock) {
            clientSockets[i] = 0; // Mark as available
            break;
        }
    }
    pthread_mutex_unlock(&clientsMutex);
    return NULL;
}

int main() {
    int serverSocket, clientSocket, addrLen;
    struct sockaddr_in address;
    pthread_t threadID;

    // Initialize clientSockets array
    memset(clientSockets, 0, sizeof(clientSockets));

    // Create socket
    if ((serverSocket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Define server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket to the port
    if (bind(serverSocket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(serverSocket, 3) < 0) {
        perror("Listen error");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        addrLen = sizeof(address);
        if ((clientSocket = accept(serverSocket, (struct sockaddr *)&address, (socklen_t*)&addrLen)) < 0) {
            perror("Accept error");
            continue;
        }

        printf("New client connected\n");

        pthread_mutex_lock(&clientsMutex);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clientSockets[i] == 0) {
                clientSockets[i] = clientSocket; // Store client socket
                break;
            }
        }
        pthread_mutex_unlock(&clientsMutex);

        // Create a new thread for the client
        if (pthread_create(&threadID, NULL, handleClient, (void *)&clientSocket) != 0) {
            perror("Thread error");
        }
    }

    close(serverSocket);
    return 0;
}