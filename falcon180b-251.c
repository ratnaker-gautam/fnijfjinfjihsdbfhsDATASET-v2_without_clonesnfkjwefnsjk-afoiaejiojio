//Falcon-180B DATASET v1.0 Category: System administration ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10
#define PORT 8080

// Struct to hold client socket information
typedef struct {
    int socket;
    char ip[16];
    int port;
} client_t;

// Array to hold all connected client sockets
client_t clients[MAX_CLIENTS];
int num_clients = 0;

// Function to send message to all connected clients
void broadcast_message(char *message) {
    for (int i = 0; i < num_clients; i++) {
        send(clients[i].socket, message, strlen(message), 0);
    }
}

// Function to handle each client connection
void *handle_client(void *arg) {
    char buffer[BUFFER_SIZE];
    client_t *client = (client_t *) arg;

    // Receive messages from client and broadcast to all other clients
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        recv(client->socket, buffer, BUFFER_SIZE, 0);
        broadcast_message(buffer);
    }

    close(client->socket);
    num_clients--;
}

// Function to accept new client connections and add to array
void *accept_connections(void *arg) {
    int server_socket = *(int *) arg;
    struct sockaddr_in client_addr;
    socklen_t addr_size = sizeof(client_addr);

    while (1) {
        client_t new_client;
        memset(&new_client, 0, sizeof(new_client));

        int client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &addr_size);
        if (client_socket == -1) {
            perror("accept");
            exit(1);
        }

        inet_ntop(AF_INET, &client_addr.sin_addr, new_client.ip, 16);
        new_client.port = ntohs(client_addr.sin_port);
        new_client.socket = client_socket;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, &new_client);

        if (num_clients >= MAX_CLIENTS) {
            close(client_socket);
        } else {
            clients[num_clients++] = new_client;
        }
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_socket, 10) == -1) {
        perror("listen");
        exit(1);
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, accept_connections, &server_socket);

    while (1) {
        sleep(1);
    }

    return 0;
}