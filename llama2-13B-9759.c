//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client and server information
struct client_server {
    int sock;  // Socket for communication
    char address[INET_ADDRSTRLEN];  // Address of the client or server
    char message[256];  // Message to be sent or received
};

// Function to create a socket and bind it to a port
void create_socket(struct client_server *client_server) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    client_server->sock = sock;
}

// Function to bind a socket to a port
void bind_port(struct client_server *client_server, int port) {
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);
    if (bind(client_server->sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }
}

// Function to listen for incoming connections
void listen_for_connections(struct client_server *client_server) {
    if (listen(client_server->sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }
    printf("Listening for incoming connections...\n");
}

// Function to accept an incoming connection
void accept_connection(struct client_server *client_server) {
    struct sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);
    int client_sock = accept(client_server->sock, (struct sockaddr *)&client_address, &client_address_len);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }
    printf("Accepted connection from %s\n", inet_ntoa(client_address.sin_addr));
    client_server->sock = client_sock;
}

// Function to send and receive messages
void send_receive_messages(struct client_server *client_server) {
    char message[256];
    printf("Enter a message: ");
    fgets(message, 256, stdin);
    send(client_server->sock, message, strlen(message), 0);
    recv(client_server->sock, client_server->message, 256, 0);
    printf("Received message: %s\n", client_server->message);
}

// Main function
int main() {
    struct client_server client_server;
    create_socket(&client_server);
    bind_port(&client_server, PORT);
    listen_for_connections(&client_server);
    accept_connection(&client_server);
    send_receive_messages(&client_server);
    close(client_server.sock);
    return 0;
}