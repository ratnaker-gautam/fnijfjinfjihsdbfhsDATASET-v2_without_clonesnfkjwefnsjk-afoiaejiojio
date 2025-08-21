//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

// Define the chat client structure
typedef struct {
    int sockfd;
    char name[MAX_MSG_SIZE];
} chat_client;

// Define the chat server structure
typedef struct {
    int sockfd;
    struct sockaddr_in addr;
    chat_client clients[MAX_CLIENTS];
    int num_clients;
} chat_server;

// Create a new chat server
chat_server* chat_server_create(int port) {
    // Allocate memory for the server
    chat_server* server = malloc(sizeof(chat_server));

    // Create the server socket
    server->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->sockfd == -1) {
        perror("socket");
        free(server);
        return NULL;
    }

    // Set the server address
    server->addr.sin_family = AF_INET;
    server->addr.sin_addr.s_addr = INADDR_ANY;
    server->addr.sin_port = htons(port);

    // Bind the server socket to the address
    if (bind(server->sockfd, (struct sockaddr*)&server->addr, sizeof(server->addr)) == -1) {
        perror("bind");
        close(server->sockfd);
        free(server);
        return NULL;
    }

    // Listen for incoming connections
    if (listen(server->sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        close(server->sockfd);
        free(server);
        return NULL;
    }

    // Initialize the list of clients
    server->num_clients = 0;
    memset(server->clients, 0, sizeof(server->clients));

    return server;
}

// Destroy a chat server
void chat_server_destroy(chat_server* server) {
    // Close the server socket
    close(server->sockfd);

    // Free the memory allocated for the server
    free(server);
}

// Add a new client to the server
int chat_server_add_client(chat_server* server, int sockfd, char* name) {
    // Check if the server is full
    if (server->num_clients >= MAX_CLIENTS) {
        return -1;
    }

    // Add the client to the list of clients
    server->clients[server->num_clients].sockfd = sockfd;
    strcpy(server->clients[server->num_clients].name, name);
    server->num_clients++;

    return 0;
}

// Remove a client from the server
void chat_server_remove_client(chat_server* server, int sockfd) {
    // Find the index of the client in the list of clients
    int i;
    for (i = 0; i < server->num_clients; i++) {
        if (server->clients[i].sockfd == sockfd) {
            break;
        }
    }

    // If the client was found, remove it from the list of clients
    if (i < server->num_clients) {
        server->clients[i] = server->clients[server->num_clients - 1];
        server->num_clients--;
    }
}

// Send a message to all clients
void chat_server_broadcast(chat_server* server, char* msg) {
    // Loop through the list of clients and send the message to each client
    int i;
    for (i = 0; i < server->num_clients; i++) {
        if (send(server->clients[i].sockfd, msg, strlen(msg), 0) == -1) {
            perror("send");
        }
    }
}

// Handle a new connection
void chat_server_handle_connection(chat_server* server) {
    // Accept the new connection
    int sockfd = accept(server->sockfd, NULL, NULL);
    if (sockfd == -1) {
        perror("accept");
        return;
    }

    // Read the client's name
    char name[MAX_MSG_SIZE];
    if (recv(sockfd, name, MAX_MSG_SIZE, 0) == -1) {
        perror("recv");
        close(sockfd);
        return;
    }

    // Add the client to the server
    if (chat_server_add_client(server, sockfd, name) == -1) {
        // The server is full, send a message to the client and close the connection
        char msg[] = "The server is full, please try again later.";
        if (send(sockfd, msg, strlen(msg), 0) == -1) {
            perror("send");
        }
        close(sockfd);
        return;
    }

    // Send a message to the client to let them know they have connected
    char msg[] = "Welcome to the chat server!";
    if (send(sockfd, msg, strlen(msg), 0) == -1) {
        perror("send");
    }

    // Broadcast a message to all clients to let them know a new client has joined
    char join_msg[MAX_MSG_SIZE];
    sprintf(join_msg, "%s has joined the chat.", name);
    chat_server_broadcast(server, join_msg);

    // Loop until the client disconnects
    while (1) {
        // Receive a message from the client
        char msg[MAX_MSG_SIZE];
        int len = recv(sockfd, msg, MAX_MSG_SIZE, 0);
        if (len == -1) {
            perror("recv");
            break;
        } else if (len == 0) {
            // The client has disconnected
            break;
        }

        // Broadcast the message to all clients
        char bcast_msg[MAX_MSG_SIZE];
        sprintf(bcast_msg, "%s: %s", name, msg);
        chat_server_broadcast(server, bcast_msg);
    }

    // Remove the client from the server
    chat_server_remove_client(server, sockfd);

    // Broadcast a message to all clients to let them know a client has left
    char leave_msg[MAX_MSG_SIZE];
    sprintf(leave_msg, "%s has left the chat.", name);
    chat_server_broadcast(server, leave_msg);

    // Close the client's socket
    close(sockfd);
}

// Main function
int main(int argc, char** argv) {
    // Check if the user specified a port number
    if (argc != 2) {
        printf("Usage: %s <port>\n", argv[0]);
        return 1;
    }

    // Parse the port number
    int port = atoi(argv[1]);

    // Create a chat server
    chat_server* server = chat_server_create(port);
    if (server == NULL) {
        return 1;
    }

    // Loop until the server is stopped
    while (1) {
        // Handle new connections
        chat_server_handle_connection(server);
    }

    // Destroy the chat server
    chat_server_destroy(server);

    return 0;
}