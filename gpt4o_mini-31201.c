//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define SERVER_PORT 7070
#define BUFFER_SIZE 1024
#define USERNAME_SIZE 32
#define MAX_USERS 100

// Structure to hold user information
typedef struct {
    int socket;
    char username[USERNAME_SIZE];
} User;

// Array to hold connected users
User users[MAX_USERS];
int userCount = 0;
pthread_mutex_t userLock;

// Function to broadcast a message to all connected users
void broadcastMessage(char *message, int senderSocket) {
    pthread_mutex_lock(&userLock);
    for (int i = 0; i < userCount; i++) {
        if (users[i].socket != senderSocket) {
            send(users[i].socket, message, strlen(message), 0);
        }
    }
    pthread_mutex_unlock(&userLock);
}

// Function to handle each connected user
void *handleUser(void *arg) {
    int newSocket = *(int *)arg;
    char buffer[BUFFER_SIZE];
    char username[USERNAME_SIZE];
    
    // Ask for username
    send(newSocket, "Enter your username: ", 21, 0);
    recv(newSocket, username, USERNAME_SIZE, 0);
    username[strcspn(username, "\n")] = 0; // remove newline
    
    // Add user to the user list
    pthread_mutex_lock(&userLock);
    users[userCount].socket = newSocket;
    strncpy(users[userCount].username, username, USERNAME_SIZE);
    userCount++;
    pthread_mutex_unlock(&userLock);

    // Welcome the user
    char welcomeMessage[BUFFER_SIZE];
    snprintf(welcomeMessage, sizeof(welcomeMessage), "%s has joined the chat.\n", username);
    broadcastMessage(welcomeMessage, newSocket);
    
    // Communication loop
    while (1) {
        int bytesReceived = recv(newSocket, buffer, BUFFER_SIZE, 0);
        if (bytesReceived <= 0) {
            break; // User disconnected
        }
        buffer[bytesReceived] = '\0';
        
        // Broadcast the message with the username prefix
        char messageToSend[BUFFER_SIZE];
        snprintf(messageToSend, sizeof(messageToSend), "%s: %s", username, buffer);
        broadcastMessage(messageToSend, newSocket);
    }
    
    // Clean-up
    pthread_mutex_lock(&userLock);
    for (int i = 0; i < userCount; i++) {
        if (users[i].socket == newSocket) {
            // Notify other users
            snprintf(welcomeMessage, sizeof(welcomeMessage), "%s has left the chat.\n", username);
            broadcastMessage(welcomeMessage, newSocket);
            users[i] = users[userCount - 1]; // Remove user
            userCount--;
            break;
        }
    }
    pthread_mutex_unlock(&userLock);
    close(newSocket);
    return NULL;
}

int main() {
    int serverSocket, newSocket;
    struct sockaddr_in serverAddr, newAddr;
    socklen_t addr_size;
    pthread_t tid;

    // Initialize user lock
    pthread_mutex_init(&userLock, NULL);
    
    // Create socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY; 
    serverAddr.sin_port = htons(SERVER_PORT);

    // Bind the socket
    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Bind failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(serverSocket, 10) == 0) {
        printf("Server listening on port %d...\n", SERVER_PORT);
    } else {
        perror("Listening failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    // Accepting incoming connections
    while (1) {
        addr_size = sizeof(newAddr);
        newSocket = accept(serverSocket, (struct sockaddr*)&newAddr, &addr_size);
        
        if (newSocket < 0) {
            perror("Accept failed");
            continue;
        }

        // Create a new thread for the user
        if (pthread_create(&tid, NULL, handleUser, (void*)&newSocket) != 0) {
            perror("Thread creation failed");
        }
    }

    // Clean up server
    close(serverSocket);
    pthread_mutex_destroy(&userLock);
    return 0;
}