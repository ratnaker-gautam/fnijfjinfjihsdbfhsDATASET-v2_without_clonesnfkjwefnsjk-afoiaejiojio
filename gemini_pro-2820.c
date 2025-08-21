//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>
#define PORT 8080

typedef struct {
    int socket;
    char name[256];
} client_t;

typedef struct {
    int num_clients;
    client_t clients[100];
} server_t;

server_t server;

void init_server() {
    server.num_clients = 0;
    for (int i = 0; i < 100; i++) {
        server.clients[i].socket = -1;
        strcpy(server.clients[i].name, "");
    }
}

int create_server() {
    int server_socket;
    struct sockaddr_in server_address;

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return -1;
    }

    // Set up the server address
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return -1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 100) == -1) {
        perror("listen");
        return -1;
    }

    return server_socket;
}

int accept_client(int server_socket) {
    int client_socket;
    struct sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);

    // Accept an incoming connection
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
    if (client_socket == -1) {
        perror("accept");
        return -1;
    }

    return client_socket;
}

void *handle_client(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[256];

    // Receive the client's name
    recv(client_socket, buffer, sizeof(buffer), 0);
    strcpy(server.clients[server.num_clients].name, buffer);

    // Send a welcome message to the client
    strcpy(buffer, "Welcome to the chat server!");
    send(client_socket, buffer, sizeof(buffer), 0);

    // Join the client to the chat room
    server.clients[server.num_clients].socket = client_socket;
    server.num_clients++;

    // Broadcast the client's name to all other clients
    for (int i = 0; i < server.num_clients; i++) {
        if (server.clients[i].socket != client_socket) {
            strcpy(buffer, server.clients[server.num_clients].name);
            strcat(buffer, " has joined the chat room!");
            send(server.clients[i].socket, buffer, sizeof(buffer), 0);
        }
    }

    // Receive and broadcast messages from the client
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        recv(client_socket, buffer, sizeof(buffer), 0);
        if (strcmp(buffer, "exit") == 0) {
            break;
        }
        for (int i = 0; i < server.num_clients; i++) {
            if (server.clients[i].socket != client_socket) {
                strcpy(buffer, server.clients[server.num_clients].name);
                strcat(buffer, ": ");
                strcat(buffer, buffer);
                send(server.clients[i].socket, buffer, sizeof(buffer), 0);
            }
        }
    }

    // Leave the client from the chat room
    server.num_clients--;
    for (int i = 0; i < server.num_clients; i++) {
        if (server.clients[i].socket == client_socket) {
            server.clients[i] = server.clients[server.num_clients];
            break;
        }
    }

    // Broadcast the client's name to all other clients
    for (int i = 0; i < server.num_clients; i++) {
        strcpy(buffer, server.clients[server.num_clients].name);
        strcat(buffer, " has left the chat room!");
        send(server.clients[i].socket, buffer, sizeof(buffer), 0);
    }

    // Close the client's socket
    close(client_socket);

    return NULL;
}

int main() {
    int server_socket, client_socket;
    pthread_t thread_id;

    // Initialize the server
    init_server();

    // Create the server socket
    server_socket = create_server();
    if (server_socket == -1) {
        return -1;
    }

    // Accept clients and handle them in separate threads
    while (1) {
        // Accept a client
        client_socket = accept_client(server_socket);
        if (client_socket == -1) {
            continue;
        }

        // Create a new thread to handle the client
        pthread_create(&thread_id, NULL, handle_client, &client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}