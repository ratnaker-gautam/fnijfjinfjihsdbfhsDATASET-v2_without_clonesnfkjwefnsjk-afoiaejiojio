//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

// Structure to hold the server and client information
typedef struct {
    int sock;   // Socket descriptor
    char address[INET_ADDRSTRLEN]; // IP address of the client
    char message[BUFFER_SIZE]; // Message from the client
} server_client_info_t;

// Function to create a socket and bind it to a specific port
int create_socket(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the address and port number for the server
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    return sock;
}

// Function to listen for incoming connections
void listen_for_connections(int sock) {
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }
}

// Function to handle incoming connections
void handle_connection(int sock) {
    server_client_info_t client_info;
    socklen_t client_len = sizeof(client_info);

    // Accept the incoming connection
    int client_sock = accept(sock, (struct sockaddr *)&client_info.address, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Read the message from the client
    read(client_sock, client_info.message, BUFFER_SIZE);

    // Print the message from the client
    printf("Received message from client: %s\n", client_info.message);

    // Send a response message back to the client
    char *response = "Hello, client!";
    send(client_sock, response, strlen(response), 0);

    // Close the socket
    close(client_sock);
}

int main() {
    int port = 8080; // Listen on port 8080
    int sock = create_socket(port);
    listen_for_connections(sock);

    while (1) {
        handle_connection(sock);
    }

    return 0;
}