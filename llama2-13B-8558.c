//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client information
struct client {
    int sock; // Socket for client connection
    char name[50]; // Name of the client
};

// Function to handle client connections
void handle_connection(int sock) {
    struct client *new_client;
    new_client = (struct client *) malloc(sizeof(struct client));
    new_client->sock = sock;
    printf("New client connected: %s\n", new_client->name);

    // Loop to handle client messages
    while (1) {
        char message[100];
        recv(new_client->sock, message, 100, 0);
        printf("Received message from %s: %s\n", new_client->name, message);

        // Send message to all connected clients
        send_message(new_client->sock, message);
    }
}

// Function to send message to all connected clients
void send_message(int sock, char *message) {
    struct client *client;
    client = (struct client *) malloc(sizeof(struct client));
    client->sock = sock;
    strcpy(client->name, "Server");

    // Send message to all connected clients
    sendto(client->sock, message, strlen(message), 0, (struct sockaddr *) NULL, 0);
}

// Function to listen for incoming connections
void listen_for_connections() {
    int sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    bind(sock, (struct sockaddr *) NULL, 0);
    listen(sock, 3);

    while (1) {
        int client_sock;
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        client_sock = accept(sock, (struct sockaddr *) &client_addr, &client_len);
        handle_connection(client_sock);
    }
}

int main() {
    listen_for_connections();
    return 0;
}