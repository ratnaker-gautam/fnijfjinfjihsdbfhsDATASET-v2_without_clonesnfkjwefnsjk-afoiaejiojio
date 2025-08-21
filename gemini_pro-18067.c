//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

typedef struct client {
    int socket;
    char name[100];
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

void *handle_client(void *arg) {
    int socket = *(int *)arg;
    char msg[MAX_MSG_SIZE];
    int msg_len;

    // Receive the client's name
    msg_len = recv(socket, msg, MAX_MSG_SIZE, 0);
    if (msg_len <= 0) {
        perror("recv");
        close(socket);
        pthread_exit(NULL);
    }
    msg[msg_len] = '\0';
    strcpy(clients[num_clients].name, msg);

    // Send a welcome message to the client
    sprintf(msg, "Welcome to the chat server, %s!", clients[num_clients].name);
    msg_len = strlen(msg);
    send(socket, msg, msg_len, 0);

    // Broadcast the client's name to all other clients
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].socket != socket) {
            sprintf(msg, "%s has joined the chat!", clients[num_clients].name);
            msg_len = strlen(msg);
            send(clients[i].socket, msg, msg_len, 0);
        }
    }
    pthread_mutex_unlock(&clients_mutex);

    // Main chat loop
    while (1) {
        msg_len = recv(socket, msg, MAX_MSG_SIZE, 0);
        if (msg_len <= 0) {
            perror("recv");
            close(socket);
            pthread_exit(NULL);
        }
        msg[msg_len] = '\0';

        // If the client sends an empty message, it means they want to leave the chat
        if (strlen(msg) == 0) {
            break;
        }

        // Broadcast the message to all other clients
        pthread_mutex_lock(&clients_mutex);
        for (int i = 0; i < num_clients; i++) {
            if (clients[i].socket != socket) {
                sprintf(msg, "%s: %s", clients[i].name, msg);
                msg_len = strlen(msg);
                send(clients[i].socket, msg, msg_len, 0);
            }
        }
        pthread_mutex_unlock(&clients_mutex);
    }

    // Broadcast the client's departure to all other clients
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].socket != socket) {
            sprintf(msg, "%s has left the chat!", clients[i].name);
            msg_len = strlen(msg);
            send(clients[i].socket, msg, msg_len, 0);
        }
    }
    pthread_mutex_unlock(&clients_mutex);

    // Remove the client from the list of clients
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].socket == socket) {
            clients[i] = clients[num_clients - 1];
            num_clients--;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);

    // Close the client's socket
    close(socket);

    pthread_exit(NULL);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    pthread_t tid;

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the server socket to be reusable
    int reuseaddr = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(reuseaddr));

    // Bind the server socket to the port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Main loop: accept incoming connections and spawn threads to handle them
    while (1) {
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // If the maximum number of clients has been reached, send a message to the client and close the socket
        if (num_clients >= MAX_CLIENTS) {
            char msg[] = "Sorry, the maximum number of clients has been reached. Please try again later.";
            int msg_len = strlen(msg);
            send(client_socket, msg, msg_len, 0);
            close(client_socket);
            continue;
        }

        // Add the client to the list of clients
        pthread_mutex_lock(&clients_mutex);
        clients[num_clients].socket = client_socket;
        num_clients++;
        pthread_mutex_unlock(&clients_mutex);

        // Create a thread to handle the client
        pthread_create(&tid, NULL, handle_client, &client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}