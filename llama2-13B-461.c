//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define MAX_MESSAGE_LENGTH 1024

struct client_info {
    int sock;
    char name[50];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind server address to socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    // Accept incoming connection
    struct client_info client;
    sock = accept(sock, (struct sockaddr *)&client.sock, (socklen_t*)&client.sock);
    if (sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Get client name
    char buffer[50];
    if (recv(sock, buffer, 50, 0) < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Print client name
    printf("Client connected: %s\n", buffer);

    // Send and receive messages
    char message[MAX_MESSAGE_LENGTH];
    while (1) {
        printf("Server> ");
        fgets(message, MAX_MESSAGE_LENGTH, stdin);
        send(sock, message, strlen(message), 0);

        char client_message[50];
        if (recv(sock, client_message, 50, 0) < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Server< %s\n", client_message);
    }

    // Close socket and client connection
    close(sock);
    printf("Client disconnected\n");

    return 0;
}