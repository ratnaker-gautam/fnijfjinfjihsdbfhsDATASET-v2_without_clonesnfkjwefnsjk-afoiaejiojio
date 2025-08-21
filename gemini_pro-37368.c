//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_SIZE 1024

// Structure to store client information
typedef struct client {
    int sockfd;
    char username[32];
    char ip[16];
} client_t;

// Array to store clients
client_t clients[MAX_CLIENTS];

// Function to handle client connections
void handle_client(int sockfd) {
    // Receive username from client
    char username[32];
    recv(sockfd, username, sizeof(username), 0);

    // Receive IP address from client
    char ip[16];
    recv(sockfd, ip, sizeof(ip), 0);

    // Add client to the list of clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].sockfd == -1) {
            clients[i].sockfd = sockfd;
            strcpy(clients[i].username, username);
            strcpy(clients[i].ip, ip);
            break;
        }
    }

    // Send welcome message to client
    char welcome_message[] = "Welcome to the chat server!";
    send(sockfd, welcome_message, sizeof(welcome_message), 0);

    // Loop to handle messages from client
    while (1) {
        // Receive message from client
        char message[MAX_MESSAGE_SIZE];
        int message_size = recv(sockfd, message, sizeof(message), 0);

        // Check if client has disconnected
        if (message_size == 0) {
            printf("Client %s disconnected.\n", username);
            break;
        }

        // Send message to all other clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd != -1 && clients[i].sockfd != sockfd) {
                send(clients[i].sockfd, message, message_size, 0);
            }
        }
    }

    // Remove client from the list of clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].sockfd == sockfd) {
            clients[i].sockfd = -1;
            break;
        }
    }
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Loop to handle client connections
    while (1) {
        // Accept connection from client
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Create a new thread to handle the client connection
        pthread_t thread;
        if (pthread_create(&thread, NULL, (void *)handle_client, (void *)client_sockfd) != 0) {
            perror("pthread_create");
            continue;
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}