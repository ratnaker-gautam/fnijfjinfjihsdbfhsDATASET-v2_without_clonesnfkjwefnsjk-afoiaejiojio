//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client information
struct client {
    int sock;    // Socket for client connection
    char name[50]; // Name of client
};

// Function to handle client connections
void handle_client(int sock) {
    char buffer[1024];
    struct client client;

    // Receive name from client
    recv(sock, buffer, 50, 0);
    client.name[0] = '\0';
    strcpy(client.name, buffer);

    // Print name and welcome message
    printf("Client connected: %s\n", client.name);

    // Loop to handle client requests
    while (1) {
        // Receive request from client
        recv(sock, buffer, 1024, 0);

        // Handle request
        if (strcmp(buffer, "greet") == 0) {
            printf("Hello, %s!\n", client.name);
        } else if (strcmp(buffer, "song") == 0) {
            printf("My favorite song is 'Happy Birthday'!\n");
        } else {
            printf("Invalid request. Please try again.\n");
        }
    }
}

// Function to handle server
void handle_server(int sock) {
    struct client clients[5]; // Array to hold client information
    int i = 0;

    // Loop to handle incoming connections
    while (1) {
        // Accept incoming connection
        accept(sock, (struct sockaddr *)NULL, (socklen_t *)NULL);

        // Create new client structure and fill in information
        clients[i].sock = sock;
        strcpy(clients[i].name, "Unknown");

        // Handle client requests
        handle_client(clients[i].sock);

        // Increment index for next client
        i++;
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_address;
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);

    // Initialize server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind server address to socket
    bind(sock, (struct sockaddr *)&server_address, sizeof(server_address));

    // Listen for incoming connections
    listen(sock, 5);

    // Handle incoming connections
    handle_server(sock);

    // Close socket
    close(sock);

    return 0;
}