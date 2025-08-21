//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_SERVER_LEN 2048

void recursive_server(int sock);
void recursive_client(int sock);

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[MAX_CLIENT_LEN];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number for the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1234);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", server.sin_port);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Recursively call the server function for each incoming connection
        recursive_server(client_sock);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}

void recursive_server(int sock) {
    char buffer[MAX_CLIENT_LEN];
    int client_sock;

    // Read data from the client
    recv(sock, buffer, MAX_CLIENT_LEN, 0);

    // Print the received message
    printf("Received message from client: %s\n", buffer);

    // Create a new socket for the client
    client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Connect the client socket to the server
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1234);
    if (connect(client_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connect failed");
        exit(1);
    }

    // Recursively call the client function for each incoming connection
    recursive_client(client_sock);

    // Close the client socket
    close(client_sock);
}

void recursive_client(int sock) {
    char buffer[MAX_SERVER_LEN];
    int server_sock;

    // Read data from the server
    recv(sock, buffer, MAX_SERVER_LEN, 0);

    // Print the received message
    printf("Received message from server: %s\n", buffer);

    // Create a new socket for the server
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Connect the server socket to the client
    struct sockaddr_in client;
    client.sin_family = AF_INET;
    client.sin_addr.s_addr = INADDR_ANY;
    client.sin_port = htons(1234);
    if (connect(server_sock, (struct sockaddr *)&client, sizeof(client)) < 0) {
        perror("Connect failed");
        exit(1);
    }

    // Recursively call the client function for each incoming connection
    recursive_client(server_sock);

    // Close the server socket
    close(server_sock);
}