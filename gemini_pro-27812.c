//GEMINI-pro DATASET v1.0 Category: System administration ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10

struct client {
    int sock;
    char username[256];
    int score;
};

struct client clients[MAX_CLIENTS];
int num_clients = 0;

void broadcast_message(char *message) {
    for (int i = 0; i < num_clients; i++) {
        send(clients[i].sock, message, strlen(message), 0);
    }
}

void handle_client(int sock) {
    char buffer[256];

    // Receive the client's username
    recv(sock, buffer, sizeof(buffer), 0);
    strcpy(clients[num_clients].username, buffer);
    num_clients++;

    // Send a welcome message to the client
    char welcome_message[256];
    sprintf(welcome_message, "Welcome to the server, %s!", clients[num_clients - 1].username);
    send(sock, welcome_message, strlen(welcome_message), 0);

    // Game loop
    while (1) {
        // Receive the client's message
        recv(sock, buffer, sizeof(buffer), 0);

        // Process the client's message
        if (strcmp(buffer, "quit") == 0) {
            // The client wants to quit the game
            break;
        } else if (strcmp(buffer, "score") == 0) {
            // The client wants to know their score
            char score_message[256];
            sprintf(score_message, "Your score is %d", clients[num_clients - 1].score);
            send(sock, score_message, strlen(score_message), 0);
        } else {
            // The client sent a message to broadcast to the other clients
            broadcast_message(buffer);
            clients[num_clients - 1].score++;
        }
    }

    // The client has quit the game
    num_clients--;
    close(sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;

    // Create the server socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the server socket to the port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for client connections
    if (listen(server_sock, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept client connections
    while (1) {
        client_addr_len = sizeof(client_addr);
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sock == -1) {
            perror("accept");
            exit(1);
        }

        // Create a thread to handle the client
        pthread_t thread;
        pthread_create(&thread, NULL, (void *)handle_client, (void *)client_sock);
    }

    return 0;
}