//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

// Define the maximum number of clients
#define MAX_CLIENTS 10

// Define the port number
#define PORT 8080

// Define the message size
#define MESSAGE_SIZE 1024

// Define the client structure
typedef struct client {
    int sock;
    char name[MESSAGE_SIZE];
    pthread_t thread;
} client;

// Define the array of clients
client clients[MAX_CLIENTS];

// Define the mutex
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the broadcast function
void broadcast(char *message) {
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].sock != -1) {
            send(clients[i].sock, message, strlen(message), 0);
        }
    }
}

// Define the client thread function
void *client_thread(void *arg) {
    int sock = *(int *)arg;
    char message[MESSAGE_SIZE];
    
    // Receive the client's name
    recv(sock, message, MESSAGE_SIZE, 0);
    strcpy(clients[sock].name, message);
    
    // Broadcast the client's name
    sprintf(message, "%s has joined the chat", clients[sock].name);
    broadcast(message);
    
    // Loop until the client disconnects
    while (1) {
        // Receive the client's message
        recv(sock, message, MESSAGE_SIZE, 0);
        
        // Broadcast the client's message
        sprintf(message, "%s: %s", clients[sock].name, message);
        broadcast(message);
    }
    
    // Close the client's socket
    close(sock);
    
    // Remove the client from the array of clients
    pthread_mutex_lock(&mutex);
    clients[sock].sock = -1;
    pthread_mutex_unlock(&mutex);
    
    return NULL;
}

// Define the main function
int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    
    // Create the server socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }
    
    // Bind the server socket to the port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }
    
    // Listen for connections
    if (listen(server_sock, MAX_CLIENTS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }
    
    // Loop until a client connects
    while (1) {
        // Accept a connection
        client_addr_len = sizeof(client_addr);
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sock == -1) {
            perror("accept");
            continue;
        }
        
        // Add the client to the array of clients
        pthread_mutex_lock(&mutex);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sock == -1) {
                clients[i].sock = client_sock;
                pthread_create(&clients[i].thread, NULL, client_thread, &clients[i].sock);
                break;
            }
        }
        pthread_mutex_unlock(&mutex);
    }
    
    // Close the server socket
    close(server_sock);
    
    return EXIT_SUCCESS;
}