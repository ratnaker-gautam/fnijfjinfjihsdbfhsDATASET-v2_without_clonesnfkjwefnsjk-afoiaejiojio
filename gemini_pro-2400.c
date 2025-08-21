//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

// Max number of clients
#define MAX_CLIENTS 100

// Max message size
#define MAX_MSG_SIZE 1024

// Client structure
typedef struct client_t {
    int sockfd;
    char name[MAX_MSG_SIZE];
} client_t;

// Client list
client_t clients[MAX_CLIENTS];

// Server socket
int server_sock;

// Broadcast a message to all clients
void broadcast(char *msg) {
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].sockfd != -1) {
            send(clients[i].sockfd, msg, strlen(msg), 0);
        }
    }
}

// Handle a client
void *handle_client(void *arg) {
    int sockfd = *(int *)arg;
    char msg[MAX_MSG_SIZE];

    // Read the client's name
    recv(sockfd, clients[sockfd].name, MAX_MSG_SIZE, 0);

    // Broadcast the client's name
    sprintf(msg, "%s has joined the chat", clients[sockfd].name);
    broadcast(msg);

    // Loop until the client disconnects
    while (1) {
        // Receive a message from the client
        recv(sockfd, msg, MAX_MSG_SIZE, 0);

        // If the client disconnected, break out of the loop
        if (strcmp(msg, "quit") == 0) {
            break;
        }

        // Broadcast the message
        sprintf(msg, "%s: %s", clients[sockfd].name, msg);
        broadcast(msg);
    }

    // Close the client's socket
    close(sockfd);

    // Remove the client from the list
    clients[sockfd].sockfd = -1;

    return NULL;
}

// Main function
int main() {
    // Create the server socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    // Bind the server socket to the port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(5000);
    bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(server_sock, MAX_CLIENTS);

    // Initialize the client list
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i].sockfd = -1;
    }

    // Loop until the server is shutdown
    while (1) {
        // Accept an incoming connection
        int sockfd = accept(server_sock, NULL, NULL);

        // If the client list is full, close the connection
        if (sockfd == -1) {
            close(sockfd);
            continue;
        }

        // Add the client to the list
        clients[sockfd].sockfd = sockfd;

        // Create a thread to handle the client
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *)&sockfd);
    }

    // Close the server socket
    close(server_sock);

    return 0;
}