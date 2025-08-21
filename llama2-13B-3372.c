//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock_client, sock_server;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create the server socket
    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        perror("Server socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number for the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock_server, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding server socket failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock_server, 3) < 0) {
        perror("Listening for incoming connections failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept an incoming connection
    sock_client = accept(sock_server, (struct sockaddr *)&client_addr, &client_len);
    if (sock_client < 0) {
        perror("Accepting incoming connection failed");
        exit(EXIT_FAILURE);
    }

    // Receive message from client
    recv(sock_client, buffer, 256, 0);
    printf("Received message from client: %s\n", buffer);

    // Send message to client
    char *message = "Hello, client!";
    send(sock_client, message, strlen(message), 0);

    // Close the client socket
    close(sock_client);

    // Close the server socket
    close(sock_server);

    return 0;
}

int main2(int argc, char *argv[]) {
    int sock_client;
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(server_addr);
    char buffer[256];

    // Create the client socket
    sock_client = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_client < 0) {
        perror("Client socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number for the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sock_client, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connecting to server failed");
        exit(EXIT_FAILURE);
    }

    // Send message to the server
    char *message = "Hello, server!";
    send(sock_client, message, strlen(message), 0);

    // Receive message from the server
    recv(sock_client, buffer, 256, 0);
    printf("Received message from server: %s\n", buffer);

    // Close the client socket
    close(sock_client);

    return 0;
}