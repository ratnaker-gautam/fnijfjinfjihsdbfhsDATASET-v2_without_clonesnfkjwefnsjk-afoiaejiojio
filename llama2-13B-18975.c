//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main() {
    int sock1, sock2;
    struct sockaddr_in server, client;
    socklen_t clnt_len = sizeof(client);
    char buffer[256];

    // Create socket 1 (server)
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
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock1, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    // Create socket 2 (client)
    sock2 = socket(AF_INET, SOCK_STREAM, 0);
    if (sock2 < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number for client
    client.sin_family = AF_INET;
    client.sin_addr.s_addr = INADDR_ANY;
    client.sin_port = htons(PORT);

    // Connect socket 2 to server
    if (connect(sock2, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connecting failed");
        exit(1);
    }

    printf("Client connected to server...\n");

    // Send and receive messages
    while (1) {
        printf("Client: > ");
        fgets(buffer, 256, stdin);
        send(sock2, buffer, strlen(buffer), 0);

        char *message = malloc(256);
        recv(sock1, message, 256, 0);
        printf("Server: < %s\n", message);

        free(message);
    }

    return 0;
}