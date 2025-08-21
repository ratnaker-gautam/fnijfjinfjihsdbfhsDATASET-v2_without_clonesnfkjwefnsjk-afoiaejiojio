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

    // Create server socket
    sock1 = socket(AF_INET, SOCK_STREAM, 0);
    if (sock1 < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set address and port number for server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind server socket to address and port
    if (bind(sock1, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock1, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept incoming connection
    sock2 = accept(sock1, (struct sockaddr *)&client, &client_len);
    if (sock2 < 0) {
        perror("accept failed");
        exit(1);
    }

    printf("Connection accepted from client...\n");

    // Loop until both players exit
    while (1) {
        // Read input from client
        read(sock2, buffer, 256);

        // Print input from client
        printf("Client says: %s\n", buffer);

        // Send response to client
        char *response = "Server says: Hello, client!";
        send(sock2, response, strlen(response), 0);

        // Receive input from server
        read(sock1, buffer, 256);

        // Print input from server
        printf("Server says: %s\n", buffer);

        // Send response to server
        response = "Client says: Hello, server!";
        send(sock1, response, strlen(response), 0);
    }

    close(sock1);
    close(sock2);

    return 0;
}