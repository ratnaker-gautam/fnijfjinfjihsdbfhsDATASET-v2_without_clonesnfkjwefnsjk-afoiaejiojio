//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_SERVER_LEN 1024

// Structure to hold client and server information
typedef struct {
    char name[MAX_CLIENT_LEN];
    char message[MAX_CLIENT_LEN];
} client_server_info_t;

// Function to handle client connections
void handle_client(int sock) {
    printf("Client connected! Waiting for message...\n");

    // Receive message from client
    char message[MAX_CLIENT_LEN];
    recv(sock, message, MAX_CLIENT_LEN, 0);

    // Print received message
    printf("Client said: %s\n", message);

    // Send a response back to the client
    char* response = "Greetings, human!";
    send(sock, response, strlen(response), 0);

    // Close the connection
    close(sock);
}

// Function to handle server listening
void handle_server() {
    printf("Server listening...\n");

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    // Set up the server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to the address and port
    bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Accept an incoming connection
    int client_sock = accept(sock, NULL, NULL);

    // Handle the client connection
    handle_client(client_sock);

    // Close the client socket
    close(client_sock);
}

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    // Set up the server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to the address and port
    bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Handle server listening
    handle_server();

    // Close the socket
    close(sock);

    return 0;
}