//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock_client, sock_server;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create the client socket
    sock_client = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_client < 0) {
        perror("Client socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock_client, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Client connection failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    strcpy(buffer, "Hello, server!");
    send(sock_client, buffer, strlen(buffer), 0);

    // Receive a message from the server
    recv(sock_client, buffer, 256, 0);
    printf("Server response: %s\n", buffer);

    // Close the client socket
    close(sock_client);

    // Create the server socket
    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        perror("Server socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind the server socket to a specific address and port
    server_addr.sin_port = htons(PORT);
    bind(sock_server, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock_server, 3);

    // Accept an incoming connection
    client_len = sizeof(client_addr);
    accept(sock_server, (struct sockaddr *)&client_addr, &client_len);

    // Send a message to the client
    strcpy(buffer, "Hello, client!");
    send(sock_server, buffer, strlen(buffer), 0);

    // Receive a message from the client
    recv(sock_server, buffer, 256, 0);
    printf("Client response: %s\n", buffer);

    // Close the server socket
    close(sock_server);

    return 0;
}