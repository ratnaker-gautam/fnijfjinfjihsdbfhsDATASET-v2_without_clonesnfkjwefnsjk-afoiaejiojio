//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define MAX_MSG_LEN 1024

// Client structure
typedef struct client {
    int sockfd;
    char name[MAX_MSG_LEN];
    char ip_addr[MAX_MSG_LEN];
} client;

// Server structure
typedef struct server {
    int sockfd;
    client clients[MAX_CLIENTS];
    int num_clients;
} server;

// Function to create a new server
server* create_server(int port) {
    server* new_server = malloc(sizeof(server));
    new_server->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (new_server->sockfd == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(new_server->sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    if (listen(new_server->sockfd, MAX_CLIENTS) == -1) {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }

    new_server->num_clients = 0;

    return new_server;
}

// Function to add a new client to the server
void add_client(server* server, int sockfd, char* name, char* ip_addr) {
    client new_client;
    new_client.sockfd = sockfd;
    strcpy(new_client.name, name);
    strcpy(new_client.ip_addr, ip_addr);

    server->clients[server->num_clients] = new_client;
    server->num_clients++;
}

// Function to remove a client from the server
void remove_client(server* server, int sockfd) {
    for (int i = 0; i < server->num_clients; i++) {
        if (server->clients[i].sockfd == sockfd) {
            server->num_clients--;
            for (int j = i; j < server->num_clients; j++) {
                server->clients[j] = server->clients[j + 1];
            }
            break;
        }
    }
}

// Function to send a message to all clients
void broadcast_message(server* server, char* message) {
    for (int i = 0; i < server->num_clients; i++) {
        if (send(server->clients[i].sockfd, message, strlen(message), 0) == -1) {
            perror("Error sending message");
            exit(EXIT_FAILURE);
        }
    }
}

// Function to handle a new client connection
void handle_client(server* server, int sockfd) {
    char buffer[MAX_MSG_LEN];
    int n;

    // Receive the client's name
    n = recv(sockfd, buffer, MAX_MSG_LEN, 0);
    if (n == -1) {
        perror("Error receiving client name");
        exit(EXIT_FAILURE);
    }
    buffer[n] = '\0';

    // Receive the client's IP address
    n = recv(sockfd, buffer, MAX_MSG_LEN, 0);
    if (n == -1) {
        perror("Error receiving client IP address");
        exit(EXIT_FAILURE);
    }
    buffer[n] = '\0';

    // Add the client to the server
    add_client(server, sockfd, buffer, buffer);

    // Send a welcome message to the client
    char welcome_message[MAX_MSG_LEN];
    sprintf(welcome_message, "Welcome to the chat server, %s!", buffer);
    if (send(sockfd, welcome_message, strlen(welcome_message), 0) == -1) {
        perror("Error sending welcome message");
        exit(EXIT_FAILURE);
    }

    // Broadcast a message to all clients announcing the new client's arrival
    char announcement_message[MAX_MSG_LEN];
    sprintf(announcement_message, "%s has joined the chat!", buffer);
    broadcast_message(server, announcement_message);

    // Loop to receive messages from the client and broadcast them to all other clients
    while ((n = recv(sockfd, buffer, MAX_MSG_LEN, 0)) > 0) {
        buffer[n] = '\0';

        // Broadcast the message to all other clients
        broadcast_message(server, buffer);
    }

    // If the client disconnected, remove them from the server and broadcast a message to all other clients announcing their departure
    remove_client(server, sockfd);
    char departure_message[MAX_MSG_LEN];
    sprintf(departure_message, "%s has left the chat!", buffer);
    broadcast_message(server, departure_message);
}

// Main function
int main(int argc, char** argv) {
    // Create a new server
    server* server = create_server(PORT);

    // Main loop to listen for new client connections and handle them
    while (1) {
        struct sockaddr_in client_addr;
        int client_len = sizeof(client_addr);
        int new_sockfd = accept(server->sockfd, (struct sockaddr*)&client_addr, &client_len);
        if (new_sockfd == -1) {
            perror("Error accepting client connection");
            exit(EXIT_FAILURE);
        }

        // Create a new thread to handle the new client connection
        pthread_t new_thread;
        pthread_create(&new_thread, NULL, (void*)handle_client, server);
    }

    return 0;
}