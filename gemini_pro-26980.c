//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define MAX_MSG_SIZE 1024

struct client_info {
    int sockfd;
    char username[32];
    pthread_t thread;
};

struct client_info clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    struct client_info *client = (struct client_info *)arg;
    char buffer[MAX_MSG_SIZE];

    // Receive the client's username
    recv(client->sockfd, buffer, sizeof(buffer), 0);
    strcpy(client->username, buffer);

    // Send a welcome message to the client
    sprintf(buffer, "Welcome to the chat server, %s!", client->username);
    send(client->sockfd, buffer, strlen(buffer), 0);

    // Broadcast the new client's arrival to all other clients
    sprintf(buffer, "%s has joined the chat.", client->username);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sockfd != client->sockfd) {
            send(clients[i].sockfd, buffer, strlen(buffer), 0);
        }
    }

    // Receive and broadcast messages from the client
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        recv(client->sockfd, buffer, sizeof(buffer), 0);
        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        // Broadcast the message to all other clients
        sprintf(buffer, "%s: %s", client->username, buffer);
        for (int i = 0; i < num_clients; i++) {
            if (clients[i].sockfd != client->sockfd) {
                send(clients[i].sockfd, buffer, strlen(buffer), 0);
            }
        }
    }

    // Remove the client from the list of clients
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sockfd == client->sockfd) {
            clients[i] = clients[num_clients - 1];
            num_clients--;
            break;
        }
    }

    // Broadcast the client's departure to all other clients
    sprintf(buffer, "%s has left the chat.", client->username);
    for (int i = 0; i < num_clients; i++) {
        send(clients[i].sockfd, buffer, strlen(buffer), 0);
    }

    // Close the client's socket
    close(client->sockfd);

    // Free the client's memory
    free(client);

    return NULL;
}

int main() {
    int server_sockfd, new_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    pthread_t thread;

    // Create the server socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections and spawn threads to handle them
    while (1) {
        client_addr_len = sizeof(client_addr);
        new_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (new_sockfd < 0) {
            perror("accept");
            exit(1);
        }

        // Add the new client to the list of clients
        clients[num_clients].sockfd = new_sockfd;
        pthread_create(&clients[num_clients].thread, NULL, handle_client, &clients[num_clients]);
        num_clients++;
    }

    // Close the server socket
    close(server_sockfd);

    return 0;
}