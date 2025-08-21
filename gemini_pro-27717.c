//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_CLIENTS 100
#define MAX_BUFFER 1024

// Client structure
typedef struct client {
    int sockfd;
    char name[MAX_BUFFER];
    char email[MAX_BUFFER];
} client_t;

// Global variables
int server_sockfd;
client_t clients[MAX_CLIENTS];
int num_clients = 0;

// Function to handle client connections
void *handle_client(void *arg) {
    client_t *client = (client_t *)arg;
    int sockfd = client->sockfd;
    
    // Receive name
    char buffer[MAX_BUFFER];
    recv(sockfd, buffer, sizeof(buffer), 0);
    strcpy(client->name, buffer);
    
    // Receive email
    recv(sockfd, buffer, sizeof(buffer), 0);
    strcpy(client->email, buffer);

    // Announce new client
    printf("New client connected: %s (%s)\n", client->name, client->email);
    
    // Send welcome message
    char welcome_msg[MAX_BUFFER];
    sprintf(welcome_msg, "Welcome to the email server, %s! Your email is %s.", client->name, client->email);
    send(sockfd, welcome_msg, strlen(welcome_msg), 0);

    // Loop to receive and send messages
    while (1) {
        recv(sockfd, buffer, sizeof(buffer), 0);
        if (strcmp(buffer, "/exit") == 0) {
            // Client wants to exit
            break;
        } else {
            // Send message to all other clients
            for (int i = 0; i < num_clients; i++) {
                if (clients[i].sockfd != sockfd) {
                    send(clients[i].sockfd, buffer, strlen(buffer), 0);
                }
            }
        }
    }
    
    // Client disconnected
    printf("Client disconnected: %s (%s)\n", client->name, client->email);
    close(sockfd);
    pthread_exit(NULL);
}

// Main function
int main() {
    // Create server socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket");
        exit(1);
    }
    
    // Set server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    
    // Bind server socket to address
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }
    
    // Listen for client connections
    if (listen(server_sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }
    
    // Main loop
    while (1) {
        // Accept client connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }
        
        // Create new client thread
        pthread_t client_thread;
        client_t *client = &clients[num_clients];
        client->sockfd = client_sockfd;
        pthread_create(&client_thread, NULL, handle_client, (void *)client);
        
        // Increment number of clients
        num_clients++;
    }
    
    // Close server socket
    close(server_sockfd);
    
    return 0;
}