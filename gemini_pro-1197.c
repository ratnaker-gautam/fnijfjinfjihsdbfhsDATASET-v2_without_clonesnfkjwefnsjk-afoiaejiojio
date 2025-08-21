//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4444

// To keep track of all connected clients
typedef struct client_t {
    int sockfd;
    char name[100];
} client_t;

// Global array to store clients
client_t clients[100];
int num_clients = 0;

// Function to handle client communication
void handle_client(client_t *client) {
    char buffer[1024];
    int n;

    // Receive message from client
    n = recv(client->sockfd, buffer, sizeof(buffer), 0);
    if (n <= 0) {
        // Client disconnected
        printf("Client %s disconnected\n", client->name);
        close(client->sockfd);
        return;
    }

    // Process message
    char *message = buffer;
    if (strncmp(message, "/join", 5) == 0) {
        // Client is joining the chat
        sscanf(message, "/join %s", client->name);
        printf("Client %s joined the chat\n", client->name);
        num_clients++;
    } else if (strncmp(message, "/leave", 6) == 0) {
        // Client is leaving the chat
        printf("Client %s left the chat\n", client->name);
        close(client->sockfd);
        num_clients--;
    } else {
        // Client is sending a message
        printf("Client %s: %s\n", client->name, message);

        // Broadcast message to all other clients
        for (int i = 0; i < num_clients; i++) {
            if (clients[i].sockfd != client->sockfd) {
                send(clients[i].sockfd, message, strlen(message), 0);
            }
        }
    }
}

int main() {
    // Create server socket
    int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to server address
    if (bind(server_sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_sockfd, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Main server loop
    while (1) {
        // Accept incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(server_sockfd, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_sockfd < 0) {
            perror("accept");
            continue;
        }

        // Add client to client array
        clients[num_clients].sockfd = client_sockfd;
        clients[num_clients].name[0] = '\0';
        num_clients++;

        // Create thread to handle client communication
        pthread_t thread;
        pthread_create(&thread, NULL, (void *) handle_client, &clients[num_clients - 1]);
    }

    // Close server socket
    close(server_sockfd);

    return EXIT_SUCCESS;
}