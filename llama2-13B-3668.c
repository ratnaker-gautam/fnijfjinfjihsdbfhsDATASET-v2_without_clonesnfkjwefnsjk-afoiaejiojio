//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock1, sock2;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create socket 1
    sock1 = socket(AF_INET, SOCK_STREAM, 0);
    if (sock1 < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number for server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind socket 1 to address and port
    if (bind(sock1, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock1, 3) < 0) {
        perror("Listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept incoming connection
    sock2 = accept(sock1, (struct sockaddr *)&client, &client_len);
    if (sock2 < 0) {
        perror("Accept failed");
        exit(1);
    }

    printf("Connection accepted from client %s...\n", inet_ntoa(client.sin_addr));

    // Game loop
    while (1) {
        // Send a message to the client
        send(sock2, "Choose rock, paper, or scissors? ", 256, 0);

        // Receive a message from the client
        recv(sock2, buffer, 256, 0);

        // Process the client's message
        if (strcmp(buffer, "rock") == 0) {
            if (strcmp(buffer, "rock") == 0) {
                printf("Client chose rock. Computer chose rock too. Tie!\n");
            } else if (strcmp(buffer, "paper") == 0) {
                printf("Client chose paper. Computer chose rock. Computer wins!\n");
            } else {
                printf("Client chose scissors. Computer chose rock. Client wins!\n");
            }
        } else if (strcmp(buffer, "paper") == 0) {
            if (strcmp(buffer, "rock") == 0) {
                printf("Client chose paper. Computer chose rock. Tie!\n");
            } else if (strcmp(buffer, "scissors") == 0) {
                printf("Client chose paper. Computer chose scissors. Computer wins!\n");
            } else {
                printf("Client chose paper. Computer chose paper. Tie!\n");
            }
        } else {
            if (strcmp(buffer, "rock") == 0) {
                printf("Client chose scissors. Computer chose rock. Computer wins!\n");
            } else if (strcmp(buffer, "paper") == 0) {
                printf("Client chose scissors. Computer chose paper. Tie!\n");
            } else {
                printf("Client chose scissors. Computer chose scissors. Tie!\n");
            }
        }

        // Close the socket
        close(sock2);
    }

    return 0;
}